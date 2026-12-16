# Emea Liability Certificate

The nightly batch picks up open emea liability certificate records and carries them into the bordereau extract.
The emea liability certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| approved flag | bool | 1 |
| status code | code | 3 |
| port of loading | str | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| contact email | str | 80 |
| line count | int | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
