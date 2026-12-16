# Storage Vessel

The nightly batch picks up open storage vessel records and carries them into the bordereau extract.
Underwriting authority limits apply to the storage vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Finance team.
