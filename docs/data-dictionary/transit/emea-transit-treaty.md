# Emea Transit Treaty

Underwriting authority limits apply to the emea transit treaty; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the emea transit treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Claims team.
