# Apac Offshore Route

Finance reconciles the apac offshore route totals against the ledger at the end of each period.
The nightly batch picks up open apac offshore route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| country code | code | 2 |
| peril code | code | 4 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Finance team.
