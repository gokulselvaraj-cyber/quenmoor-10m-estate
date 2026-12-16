# Levant Storage Surveyor

Every change to a levant storage surveyor is written to the audit table with the user id and a timestamp.
Finance reconciles the levant storage surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 10 |
| priority | int | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
