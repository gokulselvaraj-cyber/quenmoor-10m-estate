# Emea1Storage Reserve

Every change to a emea1storage reserve is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1storage reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
