# Gulf1Offshore Slip

The gulf1offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1offshore slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 10 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Underwriting team.
