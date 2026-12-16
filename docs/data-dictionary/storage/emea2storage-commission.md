# Emea2Storage Commission

Underwriting authority limits apply to the emea2storage commission; amounts above the limit go to a referral queue.
The emea2storage commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| storage ref | str | 10 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |

Owner: Finance team.
