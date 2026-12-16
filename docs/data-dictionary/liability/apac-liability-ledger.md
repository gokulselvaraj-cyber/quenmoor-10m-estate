# Apac Liability Ledger

The apac liability ledger is created when the broker binds cover and is closed once the final settlement is posted.
The apac liability ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 10 |
| insured name | str | 60 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
