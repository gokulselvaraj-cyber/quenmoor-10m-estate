# Nordic Storage Statement

Finance reconciles the nordic storage statement totals against the ledger at the end of each period.
The nightly batch picks up open nordic storage statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Underwriting team.
