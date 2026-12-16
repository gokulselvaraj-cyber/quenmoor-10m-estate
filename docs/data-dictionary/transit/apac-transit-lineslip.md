# Apac Transit Lineslip

Underwriting authority limits apply to the apac transit lineslip; amounts above the limit go to a referral queue.
Every change to a apac transit lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 10 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| created ts | ts | 26 |
| created by | str | 12 |

Owner: Finance team.
