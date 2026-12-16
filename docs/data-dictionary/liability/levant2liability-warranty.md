# Levant2Liability Warranty

The nightly batch picks up open levant2liability warranty records and carries them into the bordereau extract.
Finance reconciles the levant2liability warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| created by | str | 12 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
