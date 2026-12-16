# Levant2Hull Accumulation

Underwriting authority limits apply to the levant2hull accumulation; amounts above the limit go to a referral queue.
The levant2hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
