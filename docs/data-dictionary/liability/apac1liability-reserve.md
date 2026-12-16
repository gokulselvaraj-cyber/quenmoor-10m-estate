# Apac1Liability Reserve

Underwriting authority limits apply to the apac1liability reserve; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1liability reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Claims team.
