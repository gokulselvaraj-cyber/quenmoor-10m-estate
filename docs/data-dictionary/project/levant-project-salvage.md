# Levant Project Salvage

Underwriting authority limits apply to the levant project salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open levant project salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Finance team.
