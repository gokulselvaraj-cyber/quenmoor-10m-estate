# Nordic Marine Hold

The nightly batch picks up open nordic marine hold records and carries them into the bordereau extract.
The nightly batch picks up open nordic marine hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Operations team.
