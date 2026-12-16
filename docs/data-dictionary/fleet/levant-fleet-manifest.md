# Levant Fleet Manifest

Finance reconciles the levant fleet manifest totals against the ledger at the end of each period.
The nightly batch picks up open levant fleet manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| created ts | ts | 26 |
| priority | int | 3 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |
| insured name | str | 60 |

Owner: Underwriting team.
