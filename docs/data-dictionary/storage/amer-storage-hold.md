# Amer Storage Hold

The amer storage hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer storage hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 10 |
| container count | int | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
