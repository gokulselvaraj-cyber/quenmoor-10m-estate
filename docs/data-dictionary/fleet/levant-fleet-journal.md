# Levant Fleet Journal

The levant fleet journal is created when the broker binds cover and is closed once the final settlement is posted.
The levant fleet journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| remarks | str | 120 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| tax amount | dec | 13 |

Owner: Finance team.
