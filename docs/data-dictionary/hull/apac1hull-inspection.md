# Apac1Hull Inspection

Underwriting authority limits apply to the apac1hull inspection; amounts above the limit go to a referral queue.
The apac1hull inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
