# Emea Broker Recovery

Finance reconciles the emea broker recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea broker recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Claims team.
