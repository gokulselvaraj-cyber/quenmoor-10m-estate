# Nordic1Marine Bordereau

Underwriting authority limits apply to the nordic1marine bordereau; amounts above the limit go to a referral queue.
Finance reconciles the nordic1marine bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| country code | code | 2 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Finance team.
