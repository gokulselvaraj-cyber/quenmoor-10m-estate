# Gulf Liability Treaty

The gulf liability treaty is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf liability treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| status code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| treaty ref | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
