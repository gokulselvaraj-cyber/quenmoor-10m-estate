# Gulf Broker Bordereau

The gulf broker bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf broker bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
