# Amer1Reinsurance Surveyor

Every change to a amer1reinsurance surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1reinsurance surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| container count | int | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created by | str | 12 |
| created ts | ts | 26 |

Owner: Operations team.
