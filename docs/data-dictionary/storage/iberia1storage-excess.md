# Iberia1Storage Excess

The iberia1storage excess is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia1storage excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| country code | code | 2 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Reinsurance team.
