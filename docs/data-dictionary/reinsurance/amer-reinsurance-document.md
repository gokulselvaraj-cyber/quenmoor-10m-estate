# Amer Reinsurance Document

Finance reconciles the amer reinsurance document totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer reinsurance document; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| line count | int | 5 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Operations team.
