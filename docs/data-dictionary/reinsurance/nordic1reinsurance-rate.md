# Nordic1Reinsurance Rate

Finance reconciles the nordic1reinsurance rate totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1reinsurance rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| peril code | code | 4 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Claims team.
