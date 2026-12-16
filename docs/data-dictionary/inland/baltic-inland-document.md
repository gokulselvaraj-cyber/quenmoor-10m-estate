# Baltic Inland Document

The baltic inland document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic inland document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 12 |
| treaty ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Operations team.
