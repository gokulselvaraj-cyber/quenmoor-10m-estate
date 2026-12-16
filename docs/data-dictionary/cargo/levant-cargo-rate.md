# Levant Cargo Rate

Underwriting authority limits apply to the levant cargo rate; amounts above the limit go to a referral queue.
The levant cargo rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| status code | code | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| priority | int | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
