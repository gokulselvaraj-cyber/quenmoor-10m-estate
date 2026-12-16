# Nordic Broker Invoice

The nightly batch picks up open nordic broker invoice records and carries them into the bordereau extract.
The nordic broker invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| line count | int | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |

Owner: Operations team.
