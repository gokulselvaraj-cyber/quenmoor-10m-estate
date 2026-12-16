# Amer1Reinsurance Warranty

Finance reconciles the amer1reinsurance warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1reinsurance warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| remarks | str | 120 |
| line count | int | 5 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| priority | int | 3 |
| peril code | code | 4 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |

Owner: Claims team.
