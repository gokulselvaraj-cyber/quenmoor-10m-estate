# Apac Fleet Renewal

The nightly batch picks up open apac fleet renewal records and carries them into the bordereau extract.
Finance reconciles the apac fleet renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 10 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| port of discharge | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
