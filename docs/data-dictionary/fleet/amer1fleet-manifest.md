# Amer1Fleet Manifest

Underwriting authority limits apply to the amer1fleet manifest; amounts above the limit go to a referral queue.
Finance reconciles the amer1fleet manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Finance team.
