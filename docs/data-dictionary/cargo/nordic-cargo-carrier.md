# Nordic Cargo Carrier

Every change to a nordic cargo carrier is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic cargo carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| status code | code | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
