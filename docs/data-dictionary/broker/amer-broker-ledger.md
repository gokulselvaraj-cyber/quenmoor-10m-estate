# Amer Broker Ledger

The nightly batch picks up open amer broker ledger records and carries them into the bordereau extract.
The nightly batch picks up open amer broker ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Reinsurance team.
