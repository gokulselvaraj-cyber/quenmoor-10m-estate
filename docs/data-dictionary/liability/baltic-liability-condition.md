# Baltic Liability Condition

Underwriting authority limits apply to the baltic liability condition; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic liability condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| status code | code | 3 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Underwriting team.
