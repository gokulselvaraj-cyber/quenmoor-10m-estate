# Iberia1Project Premium

Every change to a iberia1project premium is written to the audit table with the user id and a timestamp.
The iberia1project premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| priority | int | 3 |

Owner: Reinsurance team.
