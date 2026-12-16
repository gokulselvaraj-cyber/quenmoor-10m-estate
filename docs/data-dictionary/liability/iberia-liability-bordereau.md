# Iberia Liability Bordereau

Every change to a iberia liability bordereau is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia liability bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |

Owner: Operations team.
