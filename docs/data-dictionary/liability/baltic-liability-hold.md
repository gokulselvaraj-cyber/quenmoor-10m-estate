# Baltic Liability Hold

Underwriting authority limits apply to the baltic liability hold; amounts above the limit go to a referral queue.
The baltic liability hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
