# Emea Broker Depot

Finance reconciles the emea broker depot totals against the ledger at the end of each period.
Every change to a emea broker depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| country code | code | 2 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Finance team.
