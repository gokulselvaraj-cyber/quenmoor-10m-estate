# Apac Hull Salvage

The nightly batch picks up open apac hull salvage records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Finance team.
