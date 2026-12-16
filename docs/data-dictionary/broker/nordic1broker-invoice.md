# Nordic1Broker Invoice

Underwriting authority limits apply to the nordic1broker invoice; amounts above the limit go to a referral queue.
The nordic1broker invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
