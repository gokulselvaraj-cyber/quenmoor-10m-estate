# Levant2Storage Statement

Finance reconciles the levant2storage statement totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2storage statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
