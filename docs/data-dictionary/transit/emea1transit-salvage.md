# Emea1Transit Salvage

Underwriting authority limits apply to the emea1transit salvage; amounts above the limit go to a referral queue.
Finance reconciles the emea1transit salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Operations team.
