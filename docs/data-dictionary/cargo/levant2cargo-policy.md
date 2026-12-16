# Levant2Cargo Policy

The nightly batch picks up open levant2cargo policy records and carries them into the bordereau extract.
Every change to a levant2cargo policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| cargo ref | str | 12 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| container count | int | 5 |
| vessel name | str | 40 |
| status code | code | 3 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
