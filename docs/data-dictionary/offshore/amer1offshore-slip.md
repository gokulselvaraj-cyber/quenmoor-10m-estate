# Amer1Offshore Slip

Finance reconciles the amer1offshore slip totals against the ledger at the end of each period.
Every change to a amer1offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| priority | int | 3 |
| effective date | date | 8 |
| line count | int | 5 |

Owner: Finance team.
