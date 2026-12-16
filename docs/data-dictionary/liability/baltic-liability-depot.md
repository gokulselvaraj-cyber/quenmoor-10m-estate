# Baltic Liability Depot

The nightly batch picks up open baltic liability depot records and carries them into the bordereau extract.
Finance reconciles the baltic liability depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
