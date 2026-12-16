# Levant Marine Peril

Underwriting authority limits apply to the levant marine peril; amounts above the limit go to a referral queue.
Finance reconciles the levant marine peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.
