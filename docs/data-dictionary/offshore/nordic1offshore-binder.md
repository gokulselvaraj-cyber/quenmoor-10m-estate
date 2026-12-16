# Nordic1Offshore Binder

Finance reconciles the nordic1offshore binder totals against the ledger at the end of each period.
Every change to a nordic1offshore binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 12 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Reinsurance team.
