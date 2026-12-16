# Emea Broker Settlement

The emea broker settlement is created when the broker binds cover and is closed once the final settlement is posted.
The emea broker settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| country code | code | 2 |
| remarks | str | 120 |

Owner: Underwriting team.
