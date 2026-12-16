# Emea2Reinsurance Excess

The emea2reinsurance excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2reinsurance excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| line count | int | 5 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| quantity | int | 9 |
| surveyor ref | str | 12 |

Owner: Claims team.
