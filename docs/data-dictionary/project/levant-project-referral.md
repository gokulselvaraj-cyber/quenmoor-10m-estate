# Levant Project Referral

The nightly batch picks up open levant project referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant project referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Underwriting team.
