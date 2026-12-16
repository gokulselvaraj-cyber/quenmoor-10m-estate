# Apac1Fleet Lineslip

Every change to a apac1fleet lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1fleet lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Finance team.
