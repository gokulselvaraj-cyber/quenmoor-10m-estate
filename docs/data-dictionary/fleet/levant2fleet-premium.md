# Levant2Fleet Premium

The nightly batch picks up open levant2fleet premium records and carries them into the bordereau extract.
Finance reconciles the levant2fleet premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| container count | int | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Reinsurance team.
