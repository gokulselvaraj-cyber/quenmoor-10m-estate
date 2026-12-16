# Amer1Inland Reserve

Every change to a amer1inland reserve is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1inland reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 16 |
| approved flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Operations team.
