# Baltic Inland Container

Underwriting authority limits apply to the baltic inland container; amounts above the limit go to a referral queue.
The baltic inland container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| inland ref | str | 10 |
| remarks | str | 120 |
| effective date | date | 8 |
| port of loading | str | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Finance team.
