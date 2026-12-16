# Nordic1Cargo Bordereau

The nightly batch picks up open nordic1cargo bordereau records and carries them into the bordereau extract.
The nightly batch picks up open nordic1cargo bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 16 |
| line count | int | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| country code | code | 2 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
