# Amer1Broker Claim

Every change to a amer1broker claim is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1broker claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
