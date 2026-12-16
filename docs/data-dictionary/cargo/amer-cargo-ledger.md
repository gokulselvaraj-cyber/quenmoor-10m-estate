# Amer Cargo Ledger

The amer cargo ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer cargo ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| cargo ref | str | 10 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| country code | code | 2 |
| tax amount | dec | 13 |

Owner: Underwriting team.
