# Apac Inland Allocation

The apac inland allocation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac inland allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| remarks | str | 120 |
| contact email | str | 80 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Claims team.
