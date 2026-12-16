# Amer1Offshore Warranty

The amer1offshore warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1offshore warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| offshore ref | str | 12 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Finance team.
