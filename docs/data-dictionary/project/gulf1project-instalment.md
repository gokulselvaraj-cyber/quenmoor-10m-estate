# Gulf1Project Instalment

The nightly batch picks up open gulf1project instalment records and carries them into the bordereau extract.
The gulf1project instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| status code | code | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| vessel name | str | 40 |

Owner: Finance team.
