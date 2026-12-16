# Apac1Liability Port

Finance reconciles the apac1liability port totals against the ledger at the end of each period.
The nightly batch picks up open apac1liability port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
