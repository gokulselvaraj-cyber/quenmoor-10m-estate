# Emea1Storage Bordereau

Underwriting authority limits apply to the emea1storage bordereau; amounts above the limit go to a referral queue.
Every change to a emea1storage bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Reinsurance team.
