# Baltic Marine Recovery

Finance reconciles the baltic marine recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic marine recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| vessel name | str | 40 |

Owner: Underwriting team.
