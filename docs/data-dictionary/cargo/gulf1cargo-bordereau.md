# Gulf1Cargo Bordereau

Every change to a gulf1cargo bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1cargo bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| remarks | str | 120 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Operations team.
