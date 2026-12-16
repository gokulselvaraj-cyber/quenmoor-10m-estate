# Gulf1Reinsurance Port

The nightly batch picks up open gulf1reinsurance port records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1reinsurance port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Underwriting team.
