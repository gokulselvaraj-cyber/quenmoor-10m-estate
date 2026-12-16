# Amer1Inland Quote

The nightly batch picks up open amer1inland quote records and carries them into the bordereau extract.
Finance reconciles the amer1inland quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| contact email | str | 80 |
| status code | code | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| rate pct | dec | 7 |

Owner: Claims team.
