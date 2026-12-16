# Emea2Broker Treaty

Underwriting authority limits apply to the emea2broker treaty; amounts above the limit go to a referral queue.
Finance reconciles the emea2broker treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Operations team.
