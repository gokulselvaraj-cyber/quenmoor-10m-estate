# Baltic Broker Instalment

Finance reconciles the baltic broker instalment totals against the ledger at the end of each period.
Every change to a baltic broker instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |
| expiry date | date | 8 |

Owner: Claims team.
