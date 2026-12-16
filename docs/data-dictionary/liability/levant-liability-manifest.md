# Levant Liability Manifest

Underwriting authority limits apply to the levant liability manifest; amounts above the limit go to a referral queue.
The levant liability manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Operations team.
