# Iberia Project Coverage

Underwriting authority limits apply to the iberia project coverage; amounts above the limit go to a referral queue.
The iberia project coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 16 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
