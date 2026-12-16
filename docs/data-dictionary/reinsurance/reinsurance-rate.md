# Reinsurance Rate

Finance reconciles the reinsurance rate totals against the ledger at the end of each period.
Every change to a reinsurance rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
