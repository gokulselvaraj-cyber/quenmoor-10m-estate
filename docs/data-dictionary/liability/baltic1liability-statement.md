# Baltic1Liability Statement

Every change to a baltic1liability statement is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1liability statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |
| priority | int | 3 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Reinsurance team.
