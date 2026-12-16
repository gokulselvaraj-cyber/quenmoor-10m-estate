# Levant2Liability Retrocession

Finance reconciles the levant2liability retrocession totals against the ledger at the end of each period.
The nightly batch picks up open levant2liability retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 12 |
| created by | str | 12 |
| priority | int | 3 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| currency code | code | 3 |

Owner: Reinsurance team.
