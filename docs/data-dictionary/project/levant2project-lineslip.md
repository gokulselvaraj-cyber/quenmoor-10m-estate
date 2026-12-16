# Levant2Project Lineslip

Underwriting authority limits apply to the levant2project lineslip; amounts above the limit go to a referral queue.
The levant2project lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| line count | int | 5 |
| country code | code | 2 |
| container count | int | 5 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Finance team.
