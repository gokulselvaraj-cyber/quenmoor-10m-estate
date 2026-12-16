# Gulf Liability Renewal

Finance reconciles the gulf liability renewal totals against the ledger at the end of each period.
The nightly batch picks up open gulf liability renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| insured name | str | 60 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
