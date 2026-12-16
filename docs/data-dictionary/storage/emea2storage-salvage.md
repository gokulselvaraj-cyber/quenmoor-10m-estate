# Emea2Storage Salvage

Underwriting authority limits apply to the emea2storage salvage; amounts above the limit go to a referral queue.
Finance reconciles the emea2storage salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Claims team.
