# Nordic Offshore Tariff

The nightly batch picks up open nordic offshore tariff records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic offshore tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| line count | int | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Underwriting team.
