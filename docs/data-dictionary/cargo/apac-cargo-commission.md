# Apac Cargo Commission

The apac cargo commission is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac cargo commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 12 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| priority | int | 3 |
| cargo class | code | 4 |
| container count | int | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Underwriting team.
