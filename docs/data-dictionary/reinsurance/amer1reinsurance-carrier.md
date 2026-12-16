# Amer1Reinsurance Carrier

The amer1reinsurance carrier is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| container count | int | 5 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
