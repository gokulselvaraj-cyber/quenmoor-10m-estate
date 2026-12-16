# Levant Offshore Cession

Every change to a levant offshore cession is written to the audit table with the user id and a timestamp.
Finance reconciles the levant offshore cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| country code | code | 2 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| quantity | int | 9 |

Owner: Reinsurance team.
