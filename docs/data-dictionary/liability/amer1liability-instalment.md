# Amer1Liability Instalment

Every change to a amer1liability instalment is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1liability instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| contact email | str | 80 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Operations team.
