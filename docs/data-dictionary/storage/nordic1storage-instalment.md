# Nordic1Storage Instalment

Underwriting authority limits apply to the nordic1storage instalment; amounts above the limit go to a referral queue.
The nordic1storage instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 16 |
| gross amount | dec | 15 |
| status code | code | 3 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| country code | code | 2 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Finance team.
