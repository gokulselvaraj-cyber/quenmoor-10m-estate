# Reinsurance Endorsement

Underwriting authority limits apply to the reinsurance endorsement; amounts above the limit go to a referral queue.
The reinsurance endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Finance team.
