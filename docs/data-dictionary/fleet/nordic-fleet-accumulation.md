# Nordic Fleet Accumulation

Underwriting authority limits apply to the nordic fleet accumulation; amounts above the limit go to a referral queue.
The nordic fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| priority | int | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Underwriting team.
