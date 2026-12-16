# Amer1Project Port

The amer1project port is created when the broker binds cover and is closed once the final settlement is posted.
The amer1project port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| priority | int | 3 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Underwriting team.
