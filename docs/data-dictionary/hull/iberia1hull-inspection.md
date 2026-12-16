# Iberia1Hull Inspection

Finance reconciles the iberia1hull inspection totals against the ledger at the end of each period.
Every change to a iberia1hull inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| port of discharge | str | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |
| container count | int | 5 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |

Owner: Finance team.
