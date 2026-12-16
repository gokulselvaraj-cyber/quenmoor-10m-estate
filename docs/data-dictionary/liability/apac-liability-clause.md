# Apac Liability Clause

The nightly batch picks up open apac liability clause records and carries them into the bordereau extract.
Every change to a apac liability clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| status code | code | 3 |
| voyage ref | str | 16 |
| expiry date | date | 8 |

Owner: Reinsurance team.
