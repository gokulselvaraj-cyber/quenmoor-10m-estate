# Apac1Project Cession

Every change to a apac1project cession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1project cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| priority | int | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| insured name | str | 60 |
| container count | int | 5 |
| sum insured | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Finance team.
