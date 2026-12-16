# Apac Storage Limit

Finance reconciles the apac storage limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac storage limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 16 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| priority | int | 3 |
| remarks | str | 120 |

Owner: Reinsurance team.
