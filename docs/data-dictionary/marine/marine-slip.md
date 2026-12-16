# Marine Slip

Underwriting authority limits apply to the marine slip; amounts above the limit go to a referral queue.
Every change to a marine slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Underwriting team.
