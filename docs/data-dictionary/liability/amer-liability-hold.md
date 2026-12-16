# Amer Liability Hold

The nightly batch picks up open amer liability hold records and carries them into the bordereau extract.
Finance reconciles the amer liability hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 10 |
| country code | code | 2 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
