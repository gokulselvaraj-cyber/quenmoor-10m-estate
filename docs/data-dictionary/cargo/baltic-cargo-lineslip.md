# Baltic Cargo Lineslip

Every change to a baltic cargo lineslip is written to the audit table with the user id and a timestamp.
The baltic cargo lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| priority | int | 3 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| country code | code | 2 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
