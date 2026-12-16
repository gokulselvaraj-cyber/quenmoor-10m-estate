# Emea1Liability Claim

The nightly batch picks up open emea1liability claim records and carries them into the bordereau extract.
The nightly batch picks up open emea1liability claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| created by | str | 12 |
| gross amount | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Claims team.
