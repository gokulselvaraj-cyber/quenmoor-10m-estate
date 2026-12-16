# Apac1Hull Port

The apac1hull port is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1hull port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 16 |
| peril code | code | 4 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| container count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
