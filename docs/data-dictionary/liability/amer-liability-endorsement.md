# Amer Liability Endorsement

Every change to a amer liability endorsement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer liability endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |

Owner: Operations team.
