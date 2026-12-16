# Levant2Hull Renewal

Underwriting authority limits apply to the levant2hull renewal; amounts above the limit go to a referral queue.
The levant2hull renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 10 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
