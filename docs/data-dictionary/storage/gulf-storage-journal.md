# Gulf Storage Journal

Finance reconciles the gulf storage journal totals against the ledger at the end of each period.
Finance reconciles the gulf storage journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| status code | code | 3 |
| priority | int | 3 |
| country code | code | 2 |
| container count | int | 5 |

Owner: Reinsurance team.
