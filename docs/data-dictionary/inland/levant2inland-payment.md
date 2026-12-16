# Levant2Inland Payment

The nightly batch picks up open levant2inland payment records and carries them into the bordereau extract.
Finance reconciles the levant2inland payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Reinsurance team.
