# Nordic Marine Payment

Finance reconciles the nordic marine payment totals against the ledger at the end of each period.
The nordic marine payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 16 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
