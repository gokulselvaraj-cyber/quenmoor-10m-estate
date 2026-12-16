# Gulf1Reinsurance Reserve

Underwriting authority limits apply to the gulf1reinsurance reserve; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1reinsurance reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
