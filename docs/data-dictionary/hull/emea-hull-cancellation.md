# Emea Hull Cancellation

Underwriting authority limits apply to the emea hull cancellation; amounts above the limit go to a referral queue.
Every change to a emea hull cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| insured name | str | 60 |
| container count | int | 5 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Underwriting team.
