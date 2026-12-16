# Baltic Liability Limit

Finance reconciles the baltic liability limit totals against the ledger at the end of each period.
The nightly batch picks up open baltic liability limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Underwriting team.
