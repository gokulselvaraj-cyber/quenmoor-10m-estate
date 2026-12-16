# Gulf1Project Certificate

The gulf1project certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1project certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Finance team.
