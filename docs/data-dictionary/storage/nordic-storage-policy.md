# Nordic Storage Policy

Underwriting authority limits apply to the nordic storage policy; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic storage policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| created by | str | 12 |
| lien flag | bool | 1 |

Owner: Finance team.
