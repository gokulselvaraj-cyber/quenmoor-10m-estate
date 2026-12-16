# Apac Storage Adjuster

Underwriting authority limits apply to the apac storage adjuster; amounts above the limit go to a referral queue.
The apac storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| created by | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Finance team.
