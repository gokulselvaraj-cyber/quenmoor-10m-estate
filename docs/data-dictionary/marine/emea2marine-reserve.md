# Emea2Marine Reserve

Finance reconciles the emea2marine reserve totals against the ledger at the end of each period.
The nightly batch picks up open emea2marine reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
