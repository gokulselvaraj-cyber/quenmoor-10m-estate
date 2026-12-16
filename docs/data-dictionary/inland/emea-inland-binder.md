# Emea Inland Binder

The nightly batch picks up open emea inland binder records and carries them into the bordereau extract.
Finance reconciles the emea inland binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| inland ref | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Claims team.
