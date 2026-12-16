# Baltic Liability Currency

Underwriting authority limits apply to the baltic liability currency; amounts above the limit go to a referral queue.
The baltic liability currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| country code | code | 2 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
