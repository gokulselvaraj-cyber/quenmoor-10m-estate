# Iberia1Storage Deductible

The iberia1storage deductible is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1storage deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |

Owner: Finance team.
