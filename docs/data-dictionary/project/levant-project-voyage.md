# Levant Project Voyage

The nightly batch picks up open levant project voyage records and carries them into the bordereau extract.
Finance reconciles the levant project voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Underwriting team.
