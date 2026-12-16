# Gulf Broker Manifest

Finance reconciles the gulf broker manifest totals against the ledger at the end of each period.
The nightly batch picks up open gulf broker manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| cargo class | code | 4 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| status code | code | 3 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Operations team.
