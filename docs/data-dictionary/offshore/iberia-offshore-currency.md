# Iberia Offshore Currency

Underwriting authority limits apply to the iberia offshore currency; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia offshore currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Claims team.
