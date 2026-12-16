# Amer1Storage Hold

Every change to a amer1storage hold is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1storage hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 16 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| effective date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
