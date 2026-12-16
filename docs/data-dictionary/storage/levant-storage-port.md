# Levant Storage Port

The nightly batch picks up open levant storage port records and carries them into the bordereau extract.
The levant storage port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 16 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |

Owner: Operations team.
