import requests

# Map weather codes to human-readable descriptions (simplified)
WEATHER_CODE_DESC = {
    0: "Clear sky",
    1: "Mainly clear",
    2: "Partly cloudy",
    3: "Overcast",
    45: "Fog",
    48: "Depositing rime fog",
    51: "Light drizzle",
    53: "Moderate drizzle",
    55: "Dense drizzle",
    56: "Light freezing drizzle",
    57: "Dense freezing drizzle",
    61: "Slight rain",
    63: "Moderate rain",
    65: "Heavy rain",
    66: "Light freezing rain",
    67: "Heavy freezing rain",
    71: "Slight snow fall",
    73: "Moderate snow fall",
    75: "Heavy snow fall",
    77: "Snow grains",
    80: "Slight rain showers",
    81: "Moderate rain showers",
    82: "Violent rain showers",
    85: "Slight snow showers",
    86: "Heavy snow showers",
    95: "Thunderstorm",
    96: "Thunderstorm with light hail",
    99: "Thunderstorm with heavy hail"
    # (You can extend this mapping as needed based on Open-Meteo docs)
}

def geocode(city_name):
    """
    Use Open-Meteo geocoding API to convert city name to lat, lon.
    """
    url = "https://geocoding-api.open-meteo.com/v1/search"
    params = {
        "name": city_name,
        "count": 1  # get best match
    }
    resp = requests.get(url, params=params)
    resp.raise_for_status()
    data = resp.json()
    if "results" not in data or len(data["results"]) == 0:
        return None, None
    # take the first result
    result = data["results"][0]
    return result["latitude"], result["longitude"]

def get_current_weather(lat, lon):
    """
    Call the Open-Meteo forecast API with current_weather parameter to get live data.
    """
    url = "https://api.open-meteo.com/v1/forecast"
    params = {
        "latitude": lat,
        "longitude": lon,
        "current_weather": True,
        # You can also request hourly data etc if needed
        # e.g. "hourly": "temperature_2m,relative_humidity,wind_speed_10m"
    }
    resp = requests.get(url, params=params)
    resp.raise_for_status()
    return resp.json()

def display_weather_for_city(city_name):
    lat, lon = geocode(city_name)
    if lat is None or lon is None:
        print(f"Could not find location for city '{city_name}'.")
        return

    data = get_current_weather(lat, lon)
    if "current_weather" not in data:
        print("No current weather data available.")
        return

    cw = data["current_weather"]
    temp = cw.get("temperature")
    windspeed = cw.get("windspeed")
    wcode = cw.get("weathercode")

    description = WEATHER_CODE_DESC.get(wcode, f"Unknown weather code {wcode}")

    print(f"Weather Report for {city_name.capitalize()}:")
    print(f"Latitude: {lat}, Longitude: {lon}")
    print(f"Temperature: {temp} °C")
    print(f"Wind Speed: {windspeed} m/s (or units used)")
    print(f"Weather Code: {wcode}")
    print(f"Description: {description}")

if __name__ == "__main__":
    city = input("Enter city name: ")
    display_weather_for_city(city)

