# Nordic1Offshore Warranty

The nightly batch picks up open nordic1offshore warranty records and carries them into the bordereau extract.
Every change to a nordic1offshore warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Underwriting team.
