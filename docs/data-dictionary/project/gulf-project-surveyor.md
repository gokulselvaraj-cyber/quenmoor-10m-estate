# Gulf Project Surveyor

Finance reconciles the gulf project surveyor totals against the ledger at the end of each period.
The nightly batch picks up open gulf project surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Claims team.
