# Gulf1Fleet Payment

Underwriting authority limits apply to the gulf1fleet payment; amounts above the limit go to a referral queue.
The gulf1fleet payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
