# Amer Liability Vessel

The amer liability vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer liability vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| tax amount | dec | 13 |

Owner: Operations team.
