# Baltic Broker Allocation

Every change to a baltic broker allocation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic broker allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |

Owner: Reinsurance team.
