# Levant Liability Container

The nightly batch picks up open levant liability container records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant liability container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |
| created ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |

Owner: Finance team.
