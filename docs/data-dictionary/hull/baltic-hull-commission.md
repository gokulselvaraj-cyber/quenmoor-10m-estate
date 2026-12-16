# Baltic Hull Commission

The baltic hull commission is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic hull commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |

Owner: Underwriting team.
