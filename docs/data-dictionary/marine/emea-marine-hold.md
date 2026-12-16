# Emea Marine Hold

Finance reconciles the emea marine hold totals against the ledger at the end of each period.
Every change to a emea marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Operations team.
