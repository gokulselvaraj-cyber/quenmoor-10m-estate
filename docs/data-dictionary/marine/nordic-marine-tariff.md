# Nordic Marine Tariff

Finance reconciles the nordic marine tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic marine tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| line count | int | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
