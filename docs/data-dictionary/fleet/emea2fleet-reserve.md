# Emea2Fleet Reserve

Finance reconciles the emea2fleet reserve totals against the ledger at the end of each period.
The nightly batch picks up open emea2fleet reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Finance team.
