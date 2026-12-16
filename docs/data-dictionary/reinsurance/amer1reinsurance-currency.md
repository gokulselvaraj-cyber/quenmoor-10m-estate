# Amer1Reinsurance Currency

Underwriting authority limits apply to the amer1reinsurance currency; amounts above the limit go to a referral queue.
Every change to a amer1reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Finance team.
