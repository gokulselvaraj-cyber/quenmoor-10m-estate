# Baltic Transit Exclusion

The nightly batch picks up open baltic transit exclusion records and carries them into the bordereau extract.
Finance reconciles the baltic transit exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
