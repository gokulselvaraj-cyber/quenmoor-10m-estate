# Transit Container

The nightly batch picks up open transit container records and carries them into the bordereau extract.
The transit container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| country code | code | 2 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
