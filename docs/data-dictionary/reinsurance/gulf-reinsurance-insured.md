# Gulf Reinsurance Insured

Finance reconciles the gulf reinsurance insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf reinsurance insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| peril code | code | 4 |
| container count | int | 5 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
