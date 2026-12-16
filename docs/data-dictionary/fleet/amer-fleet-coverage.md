# Amer Fleet Coverage

Finance reconciles the amer fleet coverage totals against the ledger at the end of each period.
The nightly batch picks up open amer fleet coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| priority | int | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
