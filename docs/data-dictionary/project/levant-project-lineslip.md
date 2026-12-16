# Levant Project Lineslip

Underwriting authority limits apply to the levant project lineslip; amounts above the limit go to a referral queue.
The levant project lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| vessel name | str | 40 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |

Owner: Finance team.
