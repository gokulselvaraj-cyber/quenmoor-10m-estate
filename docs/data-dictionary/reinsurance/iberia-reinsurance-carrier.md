# Iberia Reinsurance Carrier

Underwriting authority limits apply to the iberia reinsurance carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia reinsurance carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| net amount | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
