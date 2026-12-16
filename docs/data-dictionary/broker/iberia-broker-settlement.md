# Iberia Broker Settlement

Every change to a iberia broker settlement is written to the audit table with the user id and a timestamp.
The iberia broker settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Claims team.
