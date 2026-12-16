# Gulf Storage Reserve

Finance reconciles the gulf storage reserve totals against the ledger at the end of each period.
The nightly batch picks up open gulf storage reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| peril code | code | 4 |
| insured name | str | 60 |
| contact email | str | 80 |
| line count | int | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.
