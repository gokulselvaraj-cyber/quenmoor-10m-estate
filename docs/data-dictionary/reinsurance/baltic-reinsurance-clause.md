# Baltic Reinsurance Clause

The baltic reinsurance clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 10 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| status code | code | 3 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Underwriting team.
