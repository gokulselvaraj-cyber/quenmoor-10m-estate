# Levant Transit Document

Underwriting authority limits apply to the levant transit document; amounts above the limit go to a referral queue.
The levant transit document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Finance team.
