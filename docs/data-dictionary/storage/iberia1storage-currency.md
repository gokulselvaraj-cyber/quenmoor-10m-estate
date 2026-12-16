# Iberia1Storage Currency

Underwriting authority limits apply to the iberia1storage currency; amounts above the limit go to a referral queue.
The iberia1storage currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Claims team.
