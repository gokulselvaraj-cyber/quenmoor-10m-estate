# Marine Reserve

Underwriting authority limits apply to the marine reserve; amounts above the limit go to a referral queue.
The marine reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 16 |
| vessel name | str | 40 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Finance team.
