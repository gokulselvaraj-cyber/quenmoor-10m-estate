# Levant Storage Hold

The nightly batch picks up open levant storage hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant storage hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 12 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| container count | int | 5 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| updated ts | ts | 26 |

Owner: Finance team.
