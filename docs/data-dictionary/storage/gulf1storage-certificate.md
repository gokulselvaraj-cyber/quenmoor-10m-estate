# Gulf1Storage Certificate

Underwriting authority limits apply to the gulf1storage certificate; amounts above the limit go to a referral queue.
Finance reconciles the gulf1storage certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| port of loading | str | 5 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Claims team.
