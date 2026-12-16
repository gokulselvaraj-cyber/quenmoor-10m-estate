# Amer1Cargo Hold

The nightly batch picks up open amer1cargo hold records and carries them into the bordereau extract.
Finance reconciles the amer1cargo hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Claims team.
