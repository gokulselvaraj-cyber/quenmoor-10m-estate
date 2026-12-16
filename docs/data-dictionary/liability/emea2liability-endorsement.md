# Emea2Liability Endorsement

Finance reconciles the emea2liability endorsement totals against the ledger at the end of each period.
The nightly batch picks up open emea2liability endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Underwriting team.
