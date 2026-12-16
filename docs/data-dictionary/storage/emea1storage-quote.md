# Emea1Storage Quote

The nightly batch picks up open emea1storage quote records and carries them into the bordereau extract.
The emea1storage quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
