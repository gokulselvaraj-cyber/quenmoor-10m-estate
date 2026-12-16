# Levant2Marine Commission

The levant2marine commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2marine commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 10 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Claims team.
