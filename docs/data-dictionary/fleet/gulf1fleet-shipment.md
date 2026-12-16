# Gulf1Fleet Shipment

The nightly batch picks up open gulf1fleet shipment records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1fleet shipment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| contact email | str | 80 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Claims team.
