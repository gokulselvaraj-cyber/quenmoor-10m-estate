# Baltic Broker Depot

Underwriting authority limits apply to the baltic broker depot; amounts above the limit go to a referral queue.
The baltic broker depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Underwriting team.
