# Nordic Transit Cession

Underwriting authority limits apply to the nordic transit cession; amounts above the limit go to a referral queue.
Every change to a nordic transit cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 10 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| reserve amount | dec | 15 |

Owner: Finance team.
