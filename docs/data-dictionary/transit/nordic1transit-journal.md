# Nordic1Transit Journal

Finance reconciles the nordic1transit journal totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1transit journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| currency code | code | 3 |
| priority | int | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Operations team.
