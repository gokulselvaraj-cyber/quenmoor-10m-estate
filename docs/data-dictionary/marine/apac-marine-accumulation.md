# Apac Marine Accumulation

The apac marine accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac marine accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
