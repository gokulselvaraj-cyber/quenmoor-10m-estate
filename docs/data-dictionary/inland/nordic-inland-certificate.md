# Nordic Inland Certificate

Underwriting authority limits apply to the nordic inland certificate; amounts above the limit go to a referral queue.
Every change to a nordic inland certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| inland ref | str | 10 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| container count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Claims team.
