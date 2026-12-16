# Levant Marine Certificate

The nightly batch picks up open levant marine certificate records and carries them into the bordereau extract.
Finance reconciles the levant marine certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| vessel name | str | 40 |

Owner: Finance team.
