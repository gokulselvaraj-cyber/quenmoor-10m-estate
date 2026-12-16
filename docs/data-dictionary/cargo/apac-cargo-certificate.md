# Apac Cargo Certificate

Every change to a apac cargo certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the apac cargo certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 16 |
| effective date | date | 8 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| status code | code | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
