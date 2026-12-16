# Gulf Reinsurance Clause

Finance reconciles the gulf reinsurance clause totals against the ledger at the end of each period.
The nightly batch picks up open gulf reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| peril code | code | 4 |
| line count | int | 5 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Reinsurance team.
