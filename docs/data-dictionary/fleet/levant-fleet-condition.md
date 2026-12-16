# Levant Fleet Condition

Finance reconciles the levant fleet condition totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant fleet condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| settlement date | date | 8 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Claims team.
