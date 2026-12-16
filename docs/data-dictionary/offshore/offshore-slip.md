# Offshore Slip

Finance reconciles the offshore slip totals against the ledger at the end of each period.
Every change to a offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Reinsurance team.
