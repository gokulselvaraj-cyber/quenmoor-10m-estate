# Gulf1Marine Claim

Every change to a gulf1marine claim is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1marine claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| lien flag | bool | 1 |

Owner: Finance team.
