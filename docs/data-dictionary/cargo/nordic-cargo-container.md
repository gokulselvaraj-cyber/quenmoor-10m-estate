# Nordic Cargo Container

The nightly batch picks up open nordic cargo container records and carries them into the bordereau extract.
The nightly batch picks up open nordic cargo container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Operations team.
