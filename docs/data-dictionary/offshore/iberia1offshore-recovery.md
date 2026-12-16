# Iberia1Offshore Recovery

Finance reconciles the iberia1offshore recovery totals against the ledger at the end of each period.
The nightly batch picks up open iberia1offshore recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Underwriting team.
