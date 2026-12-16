# Emea2Hull Currency

Every change to a emea2hull currency is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2hull currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| line count | int | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| country code | code | 2 |
| status code | code | 3 |

Owner: Operations team.
