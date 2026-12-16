# Baltic Inland Condition

Underwriting authority limits apply to the baltic inland condition; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic inland condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Operations team.
