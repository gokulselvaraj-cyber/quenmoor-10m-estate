# Levant Project Binder

The nightly batch picks up open levant project binder records and carries them into the bordereau extract.
The nightly batch picks up open levant project binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 10 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| country code | code | 2 |

Owner: Claims team.
