# Baltic1Broker Premium

Underwriting authority limits apply to the baltic1broker premium; amounts above the limit go to a referral queue.
The baltic1broker premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 10 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| country code | code | 2 |
| status code | code | 3 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
