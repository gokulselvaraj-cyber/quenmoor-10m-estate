# Gulf1Storage Reserve

Finance reconciles the gulf1storage reserve totals against the ledger at the end of each period.
The nightly batch picks up open gulf1storage reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| insured name | str | 60 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Underwriting team.
