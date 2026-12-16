# Iberia1Broker Recovery

Underwriting authority limits apply to the iberia1broker recovery; amounts above the limit go to a referral queue.
The iberia1broker recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| effective date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
