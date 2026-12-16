# Apac1Hull Container

The nightly batch picks up open apac1hull container records and carries them into the bordereau extract.
The nightly batch picks up open apac1hull container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cargo class | code | 4 |

Owner: Claims team.
