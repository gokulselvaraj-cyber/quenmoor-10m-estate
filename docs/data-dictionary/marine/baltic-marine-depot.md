# Baltic Marine Depot

Every change to a baltic marine depot is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic marine depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
