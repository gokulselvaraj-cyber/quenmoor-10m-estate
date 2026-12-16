# Amer Liability Exposure

Finance reconciles the amer liability exposure totals against the ledger at the end of each period.
The nightly batch picks up open amer liability exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
