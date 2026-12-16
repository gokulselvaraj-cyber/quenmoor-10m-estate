# Gulf Offshore Binder

Underwriting authority limits apply to the gulf offshore binder; amounts above the limit go to a referral queue.
The gulf offshore binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Finance team.
