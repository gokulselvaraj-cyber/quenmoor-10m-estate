# Apac Reinsurance Manifest

Finance reconciles the apac reinsurance manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac reinsurance manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 16 |
| tax amount | dec | 13 |
| container count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| priority | int | 3 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
