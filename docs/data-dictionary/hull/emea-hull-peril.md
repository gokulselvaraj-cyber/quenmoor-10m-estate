# Emea Hull Peril

Underwriting authority limits apply to the emea hull peril; amounts above the limit go to a referral queue.
Every change to a emea hull peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| contact email | str | 80 |
| effective date | date | 8 |
| priority | int | 3 |
| insured name | str | 60 |
| vessel name | str | 40 |

Owner: Operations team.
