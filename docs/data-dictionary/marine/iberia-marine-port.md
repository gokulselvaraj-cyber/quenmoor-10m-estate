# Iberia Marine Port

The iberia marine port is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia marine port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| marine ref | str | 10 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| line count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
