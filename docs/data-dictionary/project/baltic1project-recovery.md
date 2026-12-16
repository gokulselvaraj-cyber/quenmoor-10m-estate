# Baltic1Project Recovery

Underwriting authority limits apply to the baltic1project recovery; amounts above the limit go to a referral queue.
Finance reconciles the baltic1project recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 10 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| created by | str | 12 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Claims team.
