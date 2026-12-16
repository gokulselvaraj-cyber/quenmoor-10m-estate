# Emea2Reinsurance Renewal

Finance reconciles the emea2reinsurance renewal totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2reinsurance renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 12 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
