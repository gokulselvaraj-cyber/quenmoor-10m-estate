# Gulf Liability Quote

Finance reconciles the gulf liability quote totals against the ledger at the end of each period.
The nightly batch picks up open gulf liability quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Operations team.
