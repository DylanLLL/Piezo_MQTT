import paho.mqtt.client as mqtt
import time

# Store energy values per cluster
energy_levels = {}

# Callback: when a message is received
def on_message(client, userdata, msg):

    print(f"Received MQTT message: {msg.payload.decode()}")

    topic = msg.topic
    payload = msg.payload.decode()

    # Extract cluster ID from topic (e.g. "cluster/3/energy")
    try:
        cluster_id = topic.split('/')[1]
        energy = float(payload)
        energy_levels[cluster_id] = energy
        total_energy = sum(energy_levels.values())

        # Print per cluster and total
        print(f"[Cluster {cluster_id}] Energy: {energy:.2f} | Total Energy: {total_energy:.2f}")
    except Exception as e:
        print("Invalid message:", payload, "from topic:", topic, "| Error:", e)

# MQTT setup
broker_ip = "192.168.149.222"  # change this to your broker's IP
# client = mqtt.Client(client_id="central_controller", callback_api_version=4)
client = mqtt.Client()
client.on_message = on_message

client.connect(broker_ip, 1883, 60)
client.subscribe("piezo/+/sensor")  # subscribe to all clusters

print("MQTT Aggregator running... (press Ctrl+C to stop)")
client.loop_forever()
