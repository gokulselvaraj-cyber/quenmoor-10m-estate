# Gulf Hull Invoice

The nightly batch picks up open gulf hull invoice records and carries them into the bordereau extract.
Every change to a gulf hull invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |

Owner: Operations team.
