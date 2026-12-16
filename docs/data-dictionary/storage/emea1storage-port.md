# Emea1Storage Port

Underwriting authority limits apply to the emea1storage port; amounts above the limit go to a referral queue.
The emea1storage port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| settlement date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
