# Emea1Inland Carrier

Every change to a emea1inland carrier is written to the audit table with the user id and a timestamp.
The emea1inland carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| broker ref | str | 14 |
| created by | str | 12 |
| country code | code | 2 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
