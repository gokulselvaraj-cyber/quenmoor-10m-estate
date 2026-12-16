# Amer1Hull Excess

Every change to a amer1hull excess is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1hull excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| line count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Operations team.
