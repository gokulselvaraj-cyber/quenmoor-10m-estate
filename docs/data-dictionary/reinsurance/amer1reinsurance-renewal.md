# Amer1Reinsurance Renewal

The nightly batch picks up open amer1reinsurance renewal records and carries them into the bordereau extract.
Finance reconciles the amer1reinsurance renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Operations team.
