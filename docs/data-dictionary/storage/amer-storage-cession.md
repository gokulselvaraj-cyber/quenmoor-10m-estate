# Amer Storage Cession

The nightly batch picks up open amer storage cession records and carries them into the bordereau extract.
Finance reconciles the amer storage cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Claims team.
