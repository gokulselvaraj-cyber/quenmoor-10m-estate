# Amer1Reinsurance Port

The nightly batch picks up open amer1reinsurance port records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1reinsurance port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| effective date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| settlement date | date | 8 |

Owner: Finance team.
