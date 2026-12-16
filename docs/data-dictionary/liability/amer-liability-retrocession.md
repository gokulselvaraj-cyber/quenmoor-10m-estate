# Amer Liability Retrocession

The nightly batch picks up open amer liability retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer liability retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 12 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Reinsurance team.
