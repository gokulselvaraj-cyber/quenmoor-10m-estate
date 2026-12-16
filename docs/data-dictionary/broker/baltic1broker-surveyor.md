# Baltic1Broker Surveyor

Underwriting authority limits apply to the baltic1broker surveyor; amounts above the limit go to a referral queue.
The baltic1broker surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| line count | int | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| created by | str | 12 |

Owner: Finance team.
