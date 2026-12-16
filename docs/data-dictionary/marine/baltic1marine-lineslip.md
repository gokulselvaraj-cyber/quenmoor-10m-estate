# Baltic1Marine Lineslip

The baltic1marine lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1marine lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| marine ref | str | 16 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| contact email | str | 80 |
| status code | code | 3 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |

Owner: Finance team.
