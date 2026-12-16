# Levant2Fleet Audit

Every change to a levant2fleet audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2fleet audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Finance team.
