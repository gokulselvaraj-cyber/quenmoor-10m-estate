# Levant Liability Bordereau

Every change to a levant liability bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the levant liability bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of loading | str | 5 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Operations team.
