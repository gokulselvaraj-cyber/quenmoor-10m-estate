# Gulf Project Clause

Finance reconciles the gulf project clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf project clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
