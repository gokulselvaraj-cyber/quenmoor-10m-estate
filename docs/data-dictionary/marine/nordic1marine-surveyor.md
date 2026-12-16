# Nordic1Marine Surveyor

The nightly batch picks up open nordic1marine surveyor records and carries them into the bordereau extract.
Every change to a nordic1marine surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 12 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| created by | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
