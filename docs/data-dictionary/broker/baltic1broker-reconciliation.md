# Baltic1Broker Reconciliation

Underwriting authority limits apply to the baltic1broker reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1broker reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| country code | code | 2 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
