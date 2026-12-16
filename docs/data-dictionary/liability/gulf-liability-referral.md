# Gulf Liability Referral

Finance reconciles the gulf liability referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf liability referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 10 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| country code | code | 2 |
| currency code | code | 3 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Underwriting team.
