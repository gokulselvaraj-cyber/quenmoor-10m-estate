# Emea Hull Excess

Underwriting authority limits apply to the emea hull excess; amounts above the limit go to a referral queue.
Every change to a emea hull excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| insured name | str | 60 |
| vessel name | str | 40 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Operations team.
