# Gulf Fleet Endorsement

Finance reconciles the gulf fleet endorsement totals against the ledger at the end of each period.
The nightly batch picks up open gulf fleet endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| country code | code | 2 |
| effective date | date | 8 |
| peril code | code | 4 |
| created by | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |

Owner: Underwriting team.
