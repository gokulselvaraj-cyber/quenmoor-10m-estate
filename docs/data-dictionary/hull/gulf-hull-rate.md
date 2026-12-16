# Gulf Hull Rate

Finance reconciles the gulf hull rate totals against the ledger at the end of each period.
Every change to a gulf hull rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| effective date | date | 8 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| country code | code | 2 |

Owner: Reinsurance team.
