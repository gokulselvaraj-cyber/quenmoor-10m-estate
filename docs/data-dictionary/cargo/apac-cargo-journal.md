# Apac Cargo Journal

Underwriting authority limits apply to the apac cargo journal; amounts above the limit go to a referral queue.
The nightly batch picks up open apac cargo journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Finance team.
