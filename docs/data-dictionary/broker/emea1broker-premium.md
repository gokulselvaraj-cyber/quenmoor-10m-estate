# Emea1Broker Premium

The emea1broker premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1broker premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Claims team.
