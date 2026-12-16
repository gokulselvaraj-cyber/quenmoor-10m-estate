# Emea1Offshore Cancellation

Every change to a emea1offshore cancellation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1offshore cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Reinsurance team.
