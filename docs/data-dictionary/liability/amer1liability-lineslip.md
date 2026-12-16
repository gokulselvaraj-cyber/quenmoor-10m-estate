# Amer1Liability Lineslip

The nightly batch picks up open amer1liability lineslip records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1liability lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| priority | int | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
