# Nordic1Offshore Incident

Every change to a nordic1offshore incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic1offshore incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| status code | code | 3 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| contact email | str | 80 |

Owner: Underwriting team.
