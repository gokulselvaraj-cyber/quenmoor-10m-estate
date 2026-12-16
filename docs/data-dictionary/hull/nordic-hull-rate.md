# Nordic Hull Rate

Finance reconciles the nordic hull rate totals against the ledger at the end of each period.
The nordic hull rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
