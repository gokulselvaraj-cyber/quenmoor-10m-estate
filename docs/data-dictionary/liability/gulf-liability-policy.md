# Gulf Liability Policy

The nightly batch picks up open gulf liability policy records and carries them into the bordereau extract.
The nightly batch picks up open gulf liability policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
