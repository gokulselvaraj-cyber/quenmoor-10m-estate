# Nordic1Offshore Endorsement

Every change to a nordic1offshore endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1offshore endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Underwriting team.
