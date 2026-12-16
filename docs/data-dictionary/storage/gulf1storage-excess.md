# Gulf1Storage Excess

Finance reconciles the gulf1storage excess totals against the ledger at the end of each period.
The nightly batch picks up open gulf1storage excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Reinsurance team.
