# Emea2Storage Container

Finance reconciles the emea2storage container totals against the ledger at the end of each period.
The nightly batch picks up open emea2storage container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
