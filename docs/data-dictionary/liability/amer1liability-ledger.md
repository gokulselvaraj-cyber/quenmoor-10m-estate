# Amer1Liability Ledger

The nightly batch picks up open amer1liability ledger records and carries them into the bordereau extract.
The nightly batch picks up open amer1liability ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
