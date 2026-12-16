# Baltic Reinsurance Deductible

The baltic reinsurance deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| quantity | int | 9 |
| expiry date | date | 8 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Underwriting team.
