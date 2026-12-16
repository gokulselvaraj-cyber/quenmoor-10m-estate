# Apac1Marine Bordereau

The nightly batch picks up open apac1marine bordereau records and carries them into the bordereau extract.
Every change to a apac1marine bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| marine ref | str | 10 |
| created by | str | 12 |
| port of loading | str | 5 |
| peril code | code | 4 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
