# Reinsurance Incident

Underwriting authority limits apply to the reinsurance incident; amounts above the limit go to a referral queue.
Finance reconciles the reinsurance incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 10 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| status code | code | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| priority | int | 3 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
