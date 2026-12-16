# Nordic Reinsurance Ledger

The nordic reinsurance ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic reinsurance ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Finance team.
