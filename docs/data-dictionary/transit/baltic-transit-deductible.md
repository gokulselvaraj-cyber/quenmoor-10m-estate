# Baltic Transit Deductible

The baltic transit deductible is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic transit deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| net amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Reinsurance team.
