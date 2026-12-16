# Emea1Cargo Route

Underwriting authority limits apply to the emea1cargo route; amounts above the limit go to a referral queue.
Every change to a emea1cargo route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| container count | int | 5 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |

Owner: Finance team.
