# Baltic Transit Renewal

The nightly batch picks up open baltic transit renewal records and carries them into the bordereau extract.
Finance reconciles the baltic transit renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
