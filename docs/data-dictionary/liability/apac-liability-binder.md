# Apac Liability Binder

Finance reconciles the apac liability binder totals against the ledger at the end of each period.
Every change to a apac liability binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Finance team.
