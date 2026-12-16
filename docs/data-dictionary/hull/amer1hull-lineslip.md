# Amer1Hull Lineslip

Underwriting authority limits apply to the amer1hull lineslip; amounts above the limit go to a referral queue.
The amer1hull lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 16 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Claims team.
