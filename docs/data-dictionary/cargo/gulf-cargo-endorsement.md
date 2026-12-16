# Gulf Cargo Endorsement

Underwriting authority limits apply to the gulf cargo endorsement; amounts above the limit go to a referral queue.
Every change to a gulf cargo endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 10 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| container count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| line count | int | 5 |

Owner: Underwriting team.
