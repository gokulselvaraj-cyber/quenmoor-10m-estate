# Baltic1Transit Currency

Every change to a baltic1transit currency is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1transit currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
