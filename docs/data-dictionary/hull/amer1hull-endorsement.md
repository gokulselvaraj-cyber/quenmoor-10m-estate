# Amer1Hull Endorsement

Every change to a amer1hull endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1hull endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
