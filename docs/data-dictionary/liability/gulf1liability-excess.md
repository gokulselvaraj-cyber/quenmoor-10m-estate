# Gulf1Liability Excess

Finance reconciles the gulf1liability excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1liability excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Claims team.
