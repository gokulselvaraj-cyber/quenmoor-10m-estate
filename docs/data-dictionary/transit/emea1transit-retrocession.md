# Emea1Transit Retrocession

Finance reconciles the emea1transit retrocession totals against the ledger at the end of each period.
The nightly batch picks up open emea1transit retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 12 |
| container count | int | 5 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| insured name | str | 60 |

Owner: Claims team.
