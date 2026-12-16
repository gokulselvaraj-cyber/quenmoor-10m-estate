# Emea Broker Manifest

Underwriting authority limits apply to the emea broker manifest; amounts above the limit go to a referral queue.
Finance reconciles the emea broker manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| tax amount | dec | 13 |
| container count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Claims team.
