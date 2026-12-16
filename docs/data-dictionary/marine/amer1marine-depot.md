# Amer1Marine Depot

Finance reconciles the amer1marine depot totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Underwriting team.
