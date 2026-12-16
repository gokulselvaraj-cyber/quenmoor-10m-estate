# Emea1Hull Cancellation

Underwriting authority limits apply to the emea1hull cancellation; amounts above the limit go to a referral queue.
Every change to a emea1hull cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Underwriting team.
