# Baltic Hull Exclusion

Finance reconciles the baltic hull exclusion totals against the ledger at the end of each period.
The nightly batch picks up open baltic hull exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
