# Iberia1Cargo Voyage

Finance reconciles the iberia1cargo voyage totals against the ledger at the end of each period.
The nightly batch picks up open iberia1cargo voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 10 |
| quantity | int | 9 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Claims team.
