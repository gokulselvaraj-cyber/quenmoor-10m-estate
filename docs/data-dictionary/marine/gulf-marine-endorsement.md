# Gulf Marine Endorsement

The gulf marine endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf marine endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Finance team.
