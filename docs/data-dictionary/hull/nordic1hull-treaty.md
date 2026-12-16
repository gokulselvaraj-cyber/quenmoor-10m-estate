# Nordic1Hull Treaty

The nightly batch picks up open nordic1hull treaty records and carries them into the bordereau extract.
The nordic1hull treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| created by | str | 12 |
| priority | int | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |

Owner: Finance team.
