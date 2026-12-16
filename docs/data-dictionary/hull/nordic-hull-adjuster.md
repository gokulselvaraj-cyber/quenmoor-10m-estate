# Nordic Hull Adjuster

The nordic hull adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic hull adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| line count | int | 5 |

Owner: Claims team.
