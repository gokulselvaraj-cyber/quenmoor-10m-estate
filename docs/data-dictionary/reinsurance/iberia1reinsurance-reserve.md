# Iberia1Reinsurance Reserve

Underwriting authority limits apply to the iberia1reinsurance reserve; amounts above the limit go to a referral queue.
The iberia1reinsurance reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| priority | int | 3 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| contact email | str | 80 |
| country code | code | 2 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
