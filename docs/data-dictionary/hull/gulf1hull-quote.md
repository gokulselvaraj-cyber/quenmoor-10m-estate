# Gulf1Hull Quote

The gulf1hull quote is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1hull quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 16 |
| expiry date | date | 8 |
| country code | code | 2 |
| currency code | code | 3 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Operations team.
