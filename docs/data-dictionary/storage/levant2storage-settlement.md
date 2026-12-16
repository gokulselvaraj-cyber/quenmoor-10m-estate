# Levant2Storage Settlement

Finance reconciles the levant2storage settlement totals against the ledger at the end of each period.
The nightly batch picks up open levant2storage settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| line count | int | 5 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
