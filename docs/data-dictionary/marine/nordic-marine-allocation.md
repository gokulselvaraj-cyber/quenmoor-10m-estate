# Nordic Marine Allocation

Every change to a nordic marine allocation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic marine allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| currency code | code | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
