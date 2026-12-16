# Iberia Marine Lineslip

Every change to a iberia marine lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 12 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| line count | int | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Claims team.
