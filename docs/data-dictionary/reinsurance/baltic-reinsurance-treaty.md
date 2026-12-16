# Baltic Reinsurance Treaty

The baltic reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| created by | str | 12 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Underwriting team.
