# Apac Liability Manifest

The nightly batch picks up open apac liability manifest records and carries them into the bordereau extract.
The apac liability manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| broker ref | str | 14 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
