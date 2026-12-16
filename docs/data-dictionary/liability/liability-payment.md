# Liability Payment

Every change to a liability payment is written to the audit table with the user id and a timestamp.
Finance reconciles the liability payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Underwriting team.
