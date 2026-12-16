# Levant2Liability Currency

The nightly batch picks up open levant2liability currency records and carries them into the bordereau extract.
Finance reconciles the levant2liability currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Finance team.
