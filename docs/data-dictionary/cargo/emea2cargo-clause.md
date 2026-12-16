# Emea2Cargo Clause

Finance reconciles the emea2cargo clause totals against the ledger at the end of each period.
The nightly batch picks up open emea2cargo clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| status code | code | 3 |
| rate pct | dec | 7 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Claims team.
