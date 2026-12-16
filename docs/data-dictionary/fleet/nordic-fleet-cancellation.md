# Nordic Fleet Cancellation

The nightly batch picks up open nordic fleet cancellation records and carries them into the bordereau extract.
The nightly batch picks up open nordic fleet cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Operations team.
