# Baltic1Storage Ledger

The baltic1storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1storage ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Claims team.
