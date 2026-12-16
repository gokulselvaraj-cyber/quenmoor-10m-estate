# Nordic Liability Statement

Finance reconciles the nordic liability statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| status code | code | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |
| line count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Claims team.
