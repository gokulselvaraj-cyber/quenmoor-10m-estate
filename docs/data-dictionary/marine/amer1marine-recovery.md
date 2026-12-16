# Amer1Marine Recovery

Every change to a amer1marine recovery is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1marine recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 10 |
| vessel name | str | 40 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Finance team.
