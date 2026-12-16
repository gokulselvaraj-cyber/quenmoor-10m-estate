# Gulf Inland Salvage

The gulf inland salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf inland salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| status code | code | 3 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
