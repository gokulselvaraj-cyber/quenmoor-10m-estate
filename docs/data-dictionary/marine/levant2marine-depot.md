# Levant2Marine Depot

Underwriting authority limits apply to the levant2marine depot; amounts above the limit go to a referral queue.
The levant2marine depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Reinsurance team.
