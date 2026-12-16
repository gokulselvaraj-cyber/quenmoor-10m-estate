# Apac Marine Statement

The nightly batch picks up open apac marine statement records and carries them into the bordereau extract.
Finance reconciles the apac marine statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| country code | code | 2 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
