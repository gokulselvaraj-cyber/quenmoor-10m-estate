# Amer1Broker Instalment

Finance reconciles the amer1broker instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1broker instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| container count | int | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| currency code | code | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Reinsurance team.
