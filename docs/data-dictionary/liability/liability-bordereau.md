# Liability Bordereau

The nightly batch picks up open liability bordereau records and carries them into the bordereau extract.
The nightly batch picks up open liability bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Underwriting team.
