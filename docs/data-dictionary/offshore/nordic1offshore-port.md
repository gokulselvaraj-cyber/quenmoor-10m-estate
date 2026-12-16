# Nordic1Offshore Port

Underwriting authority limits apply to the nordic1offshore port; amounts above the limit go to a referral queue.
The nordic1offshore port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| priority | int | 3 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
