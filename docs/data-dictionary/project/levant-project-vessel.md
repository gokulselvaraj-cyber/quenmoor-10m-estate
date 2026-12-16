# Levant Project Vessel

The levant project vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant project vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Underwriting team.
