# Baltic1Project Rate

Every change to a baltic1project rate is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1project rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| status code | code | 3 |
| treaty ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Claims team.
