# Emea2Cargo Reserve

Finance reconciles the emea2cargo reserve totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2cargo reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| currency code | code | 3 |
| container count | int | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| port of loading | str | 5 |
| line count | int | 5 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
