# Levant Liability Deductible

The levant liability deductible is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant liability deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
