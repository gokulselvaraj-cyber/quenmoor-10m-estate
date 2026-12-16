# Baltic Broker Voyage

Finance reconciles the baltic broker voyage totals against the ledger at the end of each period.
The nightly batch picks up open baltic broker voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Underwriting team.
