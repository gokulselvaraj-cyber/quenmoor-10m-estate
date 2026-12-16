# Gulf Storage Payment

The nightly batch picks up open gulf storage payment records and carries them into the bordereau extract.
Finance reconciles the gulf storage payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| line count | int | 5 |
| status code | code | 3 |
| peril code | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
