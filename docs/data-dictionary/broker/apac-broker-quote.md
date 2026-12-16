# Apac Broker Quote

Every change to a apac broker quote is written to the audit table with the user id and a timestamp.
The apac broker quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Finance team.
