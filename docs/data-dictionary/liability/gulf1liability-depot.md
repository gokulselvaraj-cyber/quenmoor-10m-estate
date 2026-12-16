# Gulf1Liability Depot

Finance reconciles the gulf1liability depot totals against the ledger at the end of each period.
The nightly batch picks up open gulf1liability depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 12 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| status code | code | 3 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Finance team.
