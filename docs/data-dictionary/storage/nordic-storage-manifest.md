# Nordic Storage Manifest

The nightly batch picks up open nordic storage manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic storage manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 10 |
| country code | code | 2 |
| created by | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |

Owner: Finance team.
