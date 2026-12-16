# Gulf Liability Certificate

The gulf liability certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf liability certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| status code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
