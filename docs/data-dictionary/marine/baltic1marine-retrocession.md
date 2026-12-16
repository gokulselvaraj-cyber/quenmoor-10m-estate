# Baltic1Marine Retrocession

The nightly batch picks up open baltic1marine retrocession records and carries them into the bordereau extract.
Finance reconciles the baltic1marine retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Underwriting team.
