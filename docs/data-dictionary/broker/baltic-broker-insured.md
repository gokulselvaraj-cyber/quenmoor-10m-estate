# Baltic Broker Insured

The nightly batch picks up open baltic broker insured records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic broker insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |

Owner: Underwriting team.
