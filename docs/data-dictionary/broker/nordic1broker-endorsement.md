# Nordic1Broker Endorsement

Underwriting authority limits apply to the nordic1broker endorsement; amounts above the limit go to a referral queue.
The nordic1broker endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Claims team.
