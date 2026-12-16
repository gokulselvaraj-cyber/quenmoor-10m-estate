# Iberia Marine Statement

The nightly batch picks up open iberia marine statement records and carries them into the bordereau extract.
Finance reconciles the iberia marine statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
