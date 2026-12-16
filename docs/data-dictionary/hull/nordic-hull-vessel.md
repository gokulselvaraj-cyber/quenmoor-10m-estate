# Nordic Hull Vessel

The nightly batch picks up open nordic hull vessel records and carries them into the bordereau extract.
Every change to a nordic hull vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| priority | int | 3 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| broker ref | str | 14 |

Owner: Operations team.
