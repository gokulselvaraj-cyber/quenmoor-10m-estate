# Apac1Fleet Commission

Underwriting authority limits apply to the apac1fleet commission; amounts above the limit go to a referral queue.
The apac1fleet commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Operations team.
