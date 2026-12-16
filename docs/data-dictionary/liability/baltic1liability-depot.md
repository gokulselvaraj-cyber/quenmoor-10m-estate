# Baltic1Liability Depot

Every change to a baltic1liability depot is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1liability depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| line count | int | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Underwriting team.
