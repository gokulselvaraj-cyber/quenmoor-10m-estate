# Nordic Broker Currency

Every change to a nordic broker currency is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic broker currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| peril code | code | 4 |
| expiry date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
