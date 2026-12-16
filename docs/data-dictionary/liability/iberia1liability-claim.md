# Iberia1Liability Claim

Underwriting authority limits apply to the iberia1liability claim; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1liability claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 10 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| peril code | code | 4 |
| broker ref | str | 14 |
| lien flag | bool | 1 |

Owner: Operations team.
