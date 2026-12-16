# Apac Cargo Insured

Finance reconciles the apac cargo insured totals against the ledger at the end of each period.
Every change to a apac cargo insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Reinsurance team.
