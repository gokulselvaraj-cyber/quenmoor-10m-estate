# Iberia Broker Condition

Underwriting authority limits apply to the iberia broker condition; amounts above the limit go to a referral queue.
The iberia broker condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| container count | int | 5 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
