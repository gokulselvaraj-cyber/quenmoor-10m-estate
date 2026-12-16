# Apac1Offshore Quote

Finance reconciles the apac1offshore quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1offshore quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| created by | str | 12 |
| status code | code | 3 |
| vessel name | str | 40 |
| insured name | str | 60 |

Owner: Claims team.
