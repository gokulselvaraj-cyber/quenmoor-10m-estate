# Emea Reinsurance Allocation

Every change to a emea reinsurance allocation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea reinsurance allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| contact email | str | 80 |
| country code | code | 2 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
