# Gulf1Inland Treaty

Underwriting authority limits apply to the gulf1inland treaty; amounts above the limit go to a referral queue.
The gulf1inland treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Reinsurance team.
