# Apac Marine Route

Underwriting authority limits apply to the apac marine route; amounts above the limit go to a referral queue.
The nightly batch picks up open apac marine route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| line count | int | 5 |
| container count | int | 5 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Claims team.
