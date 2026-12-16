# Nordic Transit Depot

The nordic transit depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic transit depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
