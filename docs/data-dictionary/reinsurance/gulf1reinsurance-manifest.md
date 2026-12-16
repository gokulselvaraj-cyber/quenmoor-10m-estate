# Gulf1Reinsurance Manifest

Every change to a gulf1reinsurance manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1reinsurance manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| effective date | date | 8 |
| settlement date | date | 8 |

Owner: Finance team.
