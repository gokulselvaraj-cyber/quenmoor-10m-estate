# Emea Project Tariff

Underwriting authority limits apply to the emea project tariff; amounts above the limit go to a referral queue.
Finance reconciles the emea project tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| peril code | code | 4 |

Owner: Operations team.
