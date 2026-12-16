# Apac1Reinsurance Hold

Finance reconciles the apac1reinsurance hold totals against the ledger at the end of each period.
The nightly batch picks up open apac1reinsurance hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Operations team.
