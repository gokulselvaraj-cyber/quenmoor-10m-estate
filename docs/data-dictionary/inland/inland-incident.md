# Inland Incident

Every change to a inland incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open inland incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of loading | str | 5 |
| status code | code | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |

Owner: Operations team.
