# Baltic Fleet Reserve

Finance reconciles the baltic fleet reserve totals against the ledger at the end of each period.
The baltic fleet reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
