# Apac1Reinsurance Claim

Every change to a apac1reinsurance claim is written to the audit table with the user id and a timestamp.
Every change to a apac1reinsurance claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |

Owner: Finance team.
