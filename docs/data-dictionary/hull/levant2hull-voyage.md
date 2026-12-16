# Levant2Hull Voyage

Underwriting authority limits apply to the levant2hull voyage; amounts above the limit go to a referral queue.
Every change to a levant2hull voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 10 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| container count | int | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Finance team.
