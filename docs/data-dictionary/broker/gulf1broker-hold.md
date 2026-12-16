# Gulf1Broker Hold

The gulf1broker hold is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1broker hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
