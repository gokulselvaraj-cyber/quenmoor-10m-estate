# Emea2Marine Certificate

The nightly batch picks up open emea2marine certificate records and carries them into the bordereau extract.
The emea2marine certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 10 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| status code | code | 3 |
| container count | int | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |
| settlement date | date | 8 |

Owner: Finance team.
