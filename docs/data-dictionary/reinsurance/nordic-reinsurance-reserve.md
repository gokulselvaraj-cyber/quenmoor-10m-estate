# Nordic Reinsurance Reserve

The nightly batch picks up open nordic reinsurance reserve records and carries them into the bordereau extract.
Finance reconciles the nordic reinsurance reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| country code | code | 2 |
| cargo class | code | 4 |
| created by | str | 12 |

Owner: Operations team.
