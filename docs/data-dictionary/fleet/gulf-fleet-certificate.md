# Gulf Fleet Certificate

The nightly batch picks up open gulf fleet certificate records and carries them into the bordereau extract.
Finance reconciles the gulf fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| container count | int | 5 |

Owner: Finance team.
