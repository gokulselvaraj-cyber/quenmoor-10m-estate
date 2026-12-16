# Nordic1Offshore Depot

Every change to a nordic1offshore depot is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic1offshore depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |

Owner: Underwriting team.
