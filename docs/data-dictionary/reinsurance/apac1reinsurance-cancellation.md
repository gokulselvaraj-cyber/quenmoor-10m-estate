# Apac1Reinsurance Cancellation

Finance reconciles the apac1reinsurance cancellation totals against the ledger at the end of each period.
Every change to a apac1reinsurance cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 12 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
