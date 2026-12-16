# Emea2Hull Claim

Finance reconciles the emea2hull claim totals against the ledger at the end of each period.
Every change to a emea2hull claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 16 |
| insured name | str | 60 |
| currency code | code | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| quantity | int | 9 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
