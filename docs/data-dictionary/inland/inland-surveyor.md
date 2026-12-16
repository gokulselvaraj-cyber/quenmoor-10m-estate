# Inland Surveyor

Finance reconciles the inland surveyor totals against the ledger at the end of each period.
Every change to a inland surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| insured name | str | 60 |
| broker ref | str | 14 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
