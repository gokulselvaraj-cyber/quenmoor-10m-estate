# Gulf Fleet Renewal

The nightly batch picks up open gulf fleet renewal records and carries them into the bordereau extract.
Finance reconciles the gulf fleet renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| port of discharge | str | 5 |
| status code | code | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| peril code | code | 4 |

Owner: Claims team.
