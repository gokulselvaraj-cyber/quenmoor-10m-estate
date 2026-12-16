# Baltic1Inland Retrocession

The nightly batch picks up open baltic1inland retrocession records and carries them into the bordereau extract.
Finance reconciles the baltic1inland retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Reinsurance team.
