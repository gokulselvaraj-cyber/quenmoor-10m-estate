# Amer1Hull Reserve

Every change to a amer1hull reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1hull reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| hull ref | str | 16 |
| treaty ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
