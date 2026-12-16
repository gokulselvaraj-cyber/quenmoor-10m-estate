# Emea1Project Certificate

The nightly batch picks up open emea1project certificate records and carries them into the bordereau extract.
The emea1project certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 10 |
| country code | code | 2 |
| contact email | str | 80 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| status code | code | 3 |
| peril code | code | 4 |
| cargo class | code | 4 |

Owner: Finance team.
