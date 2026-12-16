# Levant Marine Cancellation

Underwriting authority limits apply to the levant marine cancellation; amounts above the limit go to a referral queue.
Every change to a levant marine cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| line count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Underwriting team.
