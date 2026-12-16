# Baltic Storage Insured

Finance reconciles the baltic storage insured totals against the ledger at the end of each period.
Every change to a baltic storage insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| container count | int | 5 |
| net amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Finance team.
