# Nordic1Cargo Peril

The nordic1cargo peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1cargo peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
