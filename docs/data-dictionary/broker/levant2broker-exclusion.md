# Levant2Broker Exclusion

Finance reconciles the levant2broker exclusion totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2broker exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Reinsurance team.
