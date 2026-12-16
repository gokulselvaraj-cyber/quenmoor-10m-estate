# Apac Liability Payment

Underwriting authority limits apply to the apac liability payment; amounts above the limit go to a referral queue.
The apac liability payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| status code | code | 3 |
| approved flag | bool | 1 |

Owner: Claims team.
