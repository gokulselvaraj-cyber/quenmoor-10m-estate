# Baltic1Broker Retrocession

The nightly batch picks up open baltic1broker retrocession records and carries them into the bordereau extract.
Finance reconciles the baltic1broker retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
