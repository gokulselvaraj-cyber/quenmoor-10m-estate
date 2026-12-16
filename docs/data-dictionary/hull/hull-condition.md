# Hull Condition

The hull condition is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the hull condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| status code | code | 3 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Underwriting team.
