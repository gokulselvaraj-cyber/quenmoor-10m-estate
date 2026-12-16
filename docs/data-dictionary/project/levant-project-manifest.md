# Levant Project Manifest

The nightly batch picks up open levant project manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant project manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| currency code | code | 3 |
| broker ref | str | 14 |

Owner: Finance team.
