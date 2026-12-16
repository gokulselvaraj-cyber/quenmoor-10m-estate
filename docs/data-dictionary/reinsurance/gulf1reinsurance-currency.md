# Gulf1Reinsurance Currency

Every change to a gulf1reinsurance currency is written to the audit table with the user id and a timestamp.
Every change to a gulf1reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
