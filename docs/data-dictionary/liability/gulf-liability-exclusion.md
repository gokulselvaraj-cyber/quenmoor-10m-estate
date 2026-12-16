# Gulf Liability Exclusion

The gulf liability exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf liability exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
