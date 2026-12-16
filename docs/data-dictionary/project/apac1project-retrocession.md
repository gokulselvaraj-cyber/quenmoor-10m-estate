# Apac1Project Retrocession

Finance reconciles the apac1project retrocession totals against the ledger at the end of each period.
The nightly batch picks up open apac1project retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
