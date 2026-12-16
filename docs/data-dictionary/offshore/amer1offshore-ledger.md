# Amer1Offshore Ledger

The amer1offshore ledger is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1offshore ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 16 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| cargo class | code | 4 |
| created by | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
