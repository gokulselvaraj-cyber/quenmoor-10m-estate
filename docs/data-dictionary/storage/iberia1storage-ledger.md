# Iberia1Storage Ledger

The iberia1storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1storage ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| status code | code | 3 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
