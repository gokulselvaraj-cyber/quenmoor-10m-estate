# Baltic1Reinsurance Adjuster

The baltic1reinsurance adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1reinsurance adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| container count | int | 5 |
| status code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
