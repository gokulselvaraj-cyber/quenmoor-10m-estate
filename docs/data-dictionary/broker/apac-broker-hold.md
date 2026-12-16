# Apac Broker Hold

Finance reconciles the apac broker hold totals against the ledger at the end of each period.
The apac broker hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| broker ref | str | 10 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |
| effective date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
