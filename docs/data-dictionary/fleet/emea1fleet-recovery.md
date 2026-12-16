# Emea1Fleet Recovery

Finance reconciles the emea1fleet recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1fleet recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| currency code | code | 3 |
| country code | code | 2 |
| insured name | str | 60 |
| peril code | code | 4 |
| line count | int | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
