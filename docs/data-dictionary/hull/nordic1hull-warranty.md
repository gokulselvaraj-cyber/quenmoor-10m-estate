# Nordic1Hull Warranty

Finance reconciles the nordic1hull warranty totals against the ledger at the end of each period.
The nightly batch picks up open nordic1hull warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| country code | code | 2 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| approved flag | bool | 1 |

Owner: Operations team.
