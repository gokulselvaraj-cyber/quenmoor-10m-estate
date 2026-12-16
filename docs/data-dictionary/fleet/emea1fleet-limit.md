# Emea1Fleet Limit

Finance reconciles the emea1fleet limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1fleet limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 16 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| country code | code | 2 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Underwriting team.
