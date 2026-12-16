# Apac Transit Allocation

Underwriting authority limits apply to the apac transit allocation; amounts above the limit go to a referral queue.
Every change to a apac transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
