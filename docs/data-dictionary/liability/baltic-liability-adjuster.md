# Baltic Liability Adjuster

The baltic liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic liability adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 12 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| country code | code | 2 |

Owner: Reinsurance team.
