# Amer1Hull Treaty

The nightly batch picks up open amer1hull treaty records and carries them into the bordereau extract.
Finance reconciles the amer1hull treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
