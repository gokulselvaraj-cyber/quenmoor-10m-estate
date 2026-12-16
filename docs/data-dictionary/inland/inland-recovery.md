# Inland Recovery

Every change to a inland recovery is written to the audit table with the user id and a timestamp.
The nightly batch picks up open inland recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| remarks | str | 120 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
