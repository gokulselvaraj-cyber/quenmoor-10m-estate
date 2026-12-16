# Baltic1Storage Referral

The baltic1storage referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1storage referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Underwriting team.
