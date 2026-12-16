# Baltic Liability Cancellation

The nightly batch picks up open baltic liability cancellation records and carries them into the bordereau extract.
Every change to a baltic liability cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 16 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |

Owner: Operations team.
