# Nordic1Marine Warranty

The nightly batch picks up open nordic1marine warranty records and carries them into the bordereau extract.
Every change to a nordic1marine warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
