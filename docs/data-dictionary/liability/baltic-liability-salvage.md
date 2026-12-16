# Baltic Liability Salvage

Every change to a baltic liability salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic liability salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Operations team.
