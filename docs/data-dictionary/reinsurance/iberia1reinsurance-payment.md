# Iberia1Reinsurance Payment

Underwriting authority limits apply to the iberia1reinsurance payment; amounts above the limit go to a referral queue.
Every change to a iberia1reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Finance team.
