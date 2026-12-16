# Reinsurance Bordereau

Finance reconciles the reinsurance bordereau totals against the ledger at the end of each period.
The nightly batch picks up open reinsurance bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
