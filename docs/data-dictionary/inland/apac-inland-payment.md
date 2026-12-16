# Apac Inland Payment

The nightly batch picks up open apac inland payment records and carries them into the bordereau extract.
Every change to a apac inland payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| peril code | code | 4 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
