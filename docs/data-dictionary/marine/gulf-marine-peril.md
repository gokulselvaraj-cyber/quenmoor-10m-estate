# Gulf Marine Peril

Finance reconciles the gulf marine peril totals against the ledger at the end of each period.
The nightly batch picks up open gulf marine peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 16 |
| currency code | code | 3 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| status code | code | 3 |
| expiry date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Claims team.
