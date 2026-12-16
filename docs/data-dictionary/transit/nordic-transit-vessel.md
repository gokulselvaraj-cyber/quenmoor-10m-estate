# Nordic Transit Vessel

The nordic transit vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic transit vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
