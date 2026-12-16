# Apac1Marine Treaty

Finance reconciles the apac1marine treaty totals against the ledger at the end of each period.
The nightly batch picks up open apac1marine treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| created by | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| peril code | code | 4 |
| priority | int | 3 |
| port of discharge | str | 5 |

Owner: Operations team.
