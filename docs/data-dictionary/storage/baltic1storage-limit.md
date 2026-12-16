# Baltic1Storage Limit

Finance reconciles the baltic1storage limit totals against the ledger at the end of each period.
The nightly batch picks up open baltic1storage limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 10 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
