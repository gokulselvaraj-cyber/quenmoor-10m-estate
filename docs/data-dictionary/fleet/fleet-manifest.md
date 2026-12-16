# Fleet Manifest

The fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the fleet manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 10 |
| settlement date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |

Owner: Underwriting team.
