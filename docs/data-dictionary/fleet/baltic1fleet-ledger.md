# Baltic1Fleet Ledger

Underwriting authority limits apply to the baltic1fleet ledger; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1fleet ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Operations team.
