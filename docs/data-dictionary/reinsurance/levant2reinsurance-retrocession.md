# Levant2Reinsurance Retrocession

Underwriting authority limits apply to the levant2reinsurance retrocession; amounts above the limit go to a referral queue.
The levant2reinsurance retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| effective date | date | 8 |
| settlement date | date | 8 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
