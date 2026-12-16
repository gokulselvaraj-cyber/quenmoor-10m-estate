# Levant Broker Carrier

Every change to a levant broker carrier is written to the audit table with the user id and a timestamp.
The levant broker carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Underwriting team.
