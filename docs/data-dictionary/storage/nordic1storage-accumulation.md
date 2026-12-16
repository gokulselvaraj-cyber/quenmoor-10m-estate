# Nordic1Storage Accumulation

Every change to a nordic1storage accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| country code | code | 2 |
| remarks | str | 120 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Operations team.
