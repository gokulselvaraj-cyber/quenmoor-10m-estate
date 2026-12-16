# Emea2Cargo Excess

The nightly batch picks up open emea2cargo excess records and carries them into the bordereau extract.
The emea2cargo excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |

Owner: Reinsurance team.
