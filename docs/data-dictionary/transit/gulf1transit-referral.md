# Gulf1Transit Referral

Every change to a gulf1transit referral is written to the audit table with the user id and a timestamp.
Every change to a gulf1transit referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Finance team.
