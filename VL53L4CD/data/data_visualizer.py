import matplotlib.pyplot as plt
import pandas as pd

data = pd.read_csv("./data.csv")
data["time"] = data["time"].div(1000)

# Generate the figure and axis
fig, ax = plt.subplots(figsize=(12, 5))
ax.set(
    title="Damped Harmonic Oscillator",
    xlabel="Elapsed Time(s)",
    ylabel="Distance (mm)",
    ylim=(0, 120)
)

# Remove unncessary borders
ax.spines["top"].set_visible(False)
ax.grid(alpha=0.2)

ax.plot(data["time"], data["distance"])
fig.savefig("data.png", dpi=300, bbox_inches="tight")
