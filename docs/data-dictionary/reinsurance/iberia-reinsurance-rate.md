# Iberia Reinsurance Rate

The nightly batch picks up open iberia reinsurance rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia reinsurance rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Finance team.
