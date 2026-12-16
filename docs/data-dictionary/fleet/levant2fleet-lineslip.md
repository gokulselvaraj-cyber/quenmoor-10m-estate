# Levant2Fleet Lineslip

Every change to a levant2fleet lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2fleet lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Finance team.
