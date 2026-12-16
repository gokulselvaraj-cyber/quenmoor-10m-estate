# Gulf Fleet Binder

Underwriting authority limits apply to the gulf fleet binder; amounts above the limit go to a referral queue.
Finance reconciles the gulf fleet binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| currency code | code | 3 |
| created ts | ts | 26 |
| container count | int | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| effective date | date | 8 |
| created by | str | 12 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Operations team.
