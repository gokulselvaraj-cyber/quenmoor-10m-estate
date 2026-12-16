# Amer1Hull Invoice

The amer1hull invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1hull invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| quantity | int | 9 |
| peril code | code | 4 |

Owner: Claims team.
