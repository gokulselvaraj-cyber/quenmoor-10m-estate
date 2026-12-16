# Emea2Transit Instalment

The emea2transit instalment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2transit instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Claims team.
