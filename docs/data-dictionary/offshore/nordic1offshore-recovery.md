# Nordic1Offshore Recovery

Finance reconciles the nordic1offshore recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1offshore recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| vessel name | str | 40 |
| peril code | code | 4 |
| priority | int | 3 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Underwriting team.
