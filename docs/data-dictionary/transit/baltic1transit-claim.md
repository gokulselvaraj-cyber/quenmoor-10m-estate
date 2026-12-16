# Baltic1Transit Claim

Finance reconciles the baltic1transit claim totals against the ledger at the end of each period.
The nightly batch picks up open baltic1transit claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| sum insured | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Reinsurance team.
