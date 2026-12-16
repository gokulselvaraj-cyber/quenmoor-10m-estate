# Emea1Broker Peril

Underwriting authority limits apply to the emea1broker peril; amounts above the limit go to a referral queue.
Finance reconciles the emea1broker peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 10 |
| effective date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Operations team.
