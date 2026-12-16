# Apac Marine Premium

Underwriting authority limits apply to the apac marine premium; amounts above the limit go to a referral queue.
Finance reconciles the apac marine premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| created by | str | 12 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| country code | code | 2 |
| created ts | ts | 26 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.
