# Baltic1Inland Currency

Finance reconciles the baltic1inland currency totals against the ledger at the end of each period.
The nightly batch picks up open baltic1inland currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| gross amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Underwriting team.
