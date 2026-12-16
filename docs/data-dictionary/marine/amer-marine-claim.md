# Amer Marine Claim

Finance reconciles the amer marine claim totals against the ledger at the end of each period.
Every change to a amer marine claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Reinsurance team.
