# Gulf1Transit Voyage

The nightly batch picks up open gulf1transit voyage records and carries them into the bordereau extract.
Finance reconciles the gulf1transit voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Finance team.
