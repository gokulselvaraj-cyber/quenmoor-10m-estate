# Nordic Liability Manifest

The nightly batch picks up open nordic liability manifest records and carries them into the bordereau extract.
The nightly batch picks up open nordic liability manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| status code | code | 3 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Operations team.
