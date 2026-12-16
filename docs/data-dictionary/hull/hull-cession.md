# Hull Cession

The nightly batch picks up open hull cession records and carries them into the bordereau extract.
The nightly batch picks up open hull cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| hull ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Underwriting team.
