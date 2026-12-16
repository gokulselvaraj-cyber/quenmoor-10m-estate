# Gulf1Broker Cession

Underwriting authority limits apply to the gulf1broker cession; amounts above the limit go to a referral queue.
The gulf1broker cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Operations team.
