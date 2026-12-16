# Levant Cargo Recovery

Every change to a levant cargo recovery is written to the audit table with the user id and a timestamp.
Every change to a levant cargo recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| expiry date | date | 8 |
| country code | code | 2 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| port of loading | str | 5 |

Owner: Reinsurance team.
