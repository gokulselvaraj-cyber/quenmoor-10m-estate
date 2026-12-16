# Nordic Liability Coverage

The nordic liability coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic liability coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created by | str | 12 |
| insured name | str | 60 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Claims team.
