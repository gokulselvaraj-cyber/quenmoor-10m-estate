# Levant Cargo Certificate

Underwriting authority limits apply to the levant cargo certificate; amounts above the limit go to a referral queue.
The levant cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| created by | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
