# Marine Manifest

Underwriting authority limits apply to the marine manifest; amounts above the limit go to a referral queue.
The marine manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
