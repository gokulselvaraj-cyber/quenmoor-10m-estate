# Nordic1Storage Premium

The nordic1storage premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1storage premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| storage ref | str | 10 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
