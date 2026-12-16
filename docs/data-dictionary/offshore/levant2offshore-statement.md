# Levant2Offshore Statement

Finance reconciles the levant2offshore statement totals against the ledger at the end of each period.
The nightly batch picks up open levant2offshore statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 16 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| container count | int | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Reinsurance team.
