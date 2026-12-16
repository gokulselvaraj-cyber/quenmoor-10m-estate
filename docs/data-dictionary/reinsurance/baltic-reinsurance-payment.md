# Baltic Reinsurance Payment

Every change to a baltic reinsurance payment is written to the audit table with the user id and a timestamp.
The baltic reinsurance payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| status code | code | 3 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Reinsurance team.
