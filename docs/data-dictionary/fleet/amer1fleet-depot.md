# Amer1Fleet Depot

Finance reconciles the amer1fleet depot totals against the ledger at the end of each period.
Every change to a amer1fleet depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
