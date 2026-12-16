# Levant2Fleet Slip

Every change to a levant2fleet slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2fleet slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| cargo class | code | 4 |
| container count | int | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| line count | int | 5 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
