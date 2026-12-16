# Gulf1Transit Adjuster

Every change to a gulf1transit adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1transit adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Finance team.
