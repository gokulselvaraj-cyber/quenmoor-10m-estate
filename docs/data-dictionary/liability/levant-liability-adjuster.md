# Levant Liability Adjuster

The nightly batch picks up open levant liability adjuster records and carries them into the bordereau extract.
Finance reconciles the levant liability adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| status code | code | 3 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
