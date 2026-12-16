# Nordic Transit Payment

The nightly batch picks up open nordic transit payment records and carries them into the bordereau extract.
The nightly batch picks up open nordic transit payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| peril code | code | 4 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Claims team.
