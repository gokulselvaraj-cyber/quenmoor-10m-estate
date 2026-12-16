# Iberia Project Recovery

The nightly batch picks up open iberia project recovery records and carries them into the bordereau extract.
Every change to a iberia project recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| contact email | str | 80 |
| port of loading | str | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Underwriting team.
