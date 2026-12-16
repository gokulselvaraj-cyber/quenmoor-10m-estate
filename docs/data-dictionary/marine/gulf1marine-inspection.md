# Gulf1Marine Inspection

The gulf1marine inspection is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1marine inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 12 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| priority | int | 3 |

Owner: Claims team.
