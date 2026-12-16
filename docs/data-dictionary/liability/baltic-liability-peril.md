# Baltic Liability Peril

Underwriting authority limits apply to the baltic liability peril; amounts above the limit go to a referral queue.
The baltic liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| remarks | str | 120 |
| created by | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| status code | code | 3 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Underwriting team.
