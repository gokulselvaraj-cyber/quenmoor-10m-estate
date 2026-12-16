# Gulf Reinsurance Condition

Finance reconciles the gulf reinsurance condition totals against the ledger at the end of each period.
The nightly batch picks up open gulf reinsurance condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 10 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Operations team.
