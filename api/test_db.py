from database import get_connection

try:
    conn = get_connection()
    print("Connected to PostgreSQL successfully!")

    cursor = conn.cursor()
    cursor.execute("SELECT current_database();")

    print("Database:", cursor.fetchone()[0])

    cursor.close()
    conn.close()

except Exception as e:
    print("Database connection failed:")
    print(e)