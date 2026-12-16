# Gulf1Liability Accumulation

Finance reconciles the gulf1liability accumulation totals against the ledger at the end of each period.
The gulf1liability accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Operations team.
