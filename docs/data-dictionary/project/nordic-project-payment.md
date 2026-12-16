# Nordic Project Payment

The nightly batch picks up open nordic project payment records and carries them into the bordereau extract.
The nordic project payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
