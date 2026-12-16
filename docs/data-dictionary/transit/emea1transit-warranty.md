# Emea1Transit Warranty

Every change to a emea1transit warranty is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1transit warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| transit ref | str | 10 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| remarks | str | 120 |
| priority | int | 3 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
