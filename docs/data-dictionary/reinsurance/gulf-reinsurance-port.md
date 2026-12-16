# Gulf Reinsurance Port

The nightly batch picks up open gulf reinsurance port records and carries them into the bordereau extract.
Finance reconciles the gulf reinsurance port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Operations team.
