# Baltic Inland Invoice

The nightly batch picks up open baltic inland invoice records and carries them into the bordereau extract.
Finance reconciles the baltic inland invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 16 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
