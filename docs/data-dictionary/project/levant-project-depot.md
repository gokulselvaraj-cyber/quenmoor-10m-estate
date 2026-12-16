# Levant Project Depot

The nightly batch picks up open levant project depot records and carries them into the bordereau extract.
The levant project depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 10 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
