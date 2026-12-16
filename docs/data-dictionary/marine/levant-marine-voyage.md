# Levant Marine Voyage

Every change to a levant marine voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant marine voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 16 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
