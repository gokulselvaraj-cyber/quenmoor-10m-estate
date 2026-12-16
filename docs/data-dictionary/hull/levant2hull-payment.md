# Levant2Hull Payment

The nightly batch picks up open levant2hull payment records and carries them into the bordereau extract.
Finance reconciles the levant2hull payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| hull ref | str | 10 |
| expiry date | date | 8 |
| created by | str | 12 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Underwriting team.
