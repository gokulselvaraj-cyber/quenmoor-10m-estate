# Emea2Broker Settlement

Finance reconciles the emea2broker settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2broker settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| container count | int | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Operations team.
