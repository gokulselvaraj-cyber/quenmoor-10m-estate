# Emea1Inland Premium

Finance reconciles the emea1inland premium totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1inland premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 12 |
| broker ref | str | 14 |
| peril code | code | 4 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| container count | int | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
