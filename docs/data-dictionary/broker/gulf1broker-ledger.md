# Gulf1Broker Ledger

The nightly batch picks up open gulf1broker ledger records and carries them into the bordereau extract.
The nightly batch picks up open gulf1broker ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| broker ref | str | 16 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| container count | int | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
