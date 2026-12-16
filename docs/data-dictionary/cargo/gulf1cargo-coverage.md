# Gulf1Cargo Coverage

Underwriting authority limits apply to the gulf1cargo coverage; amounts above the limit go to a referral queue.
The gulf1cargo coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 16 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| country code | code | 2 |

Owner: Operations team.
