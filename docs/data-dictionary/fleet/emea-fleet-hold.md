# Emea Fleet Hold

The emea fleet hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea fleet hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Finance team.
