# Iberia Cargo Referral

Underwriting authority limits apply to the iberia cargo referral; amounts above the limit go to a referral queue.
The iberia cargo referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
