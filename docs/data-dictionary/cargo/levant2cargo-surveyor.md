# Levant2Cargo Surveyor

Finance reconciles the levant2cargo surveyor totals against the ledger at the end of each period.
Every change to a levant2cargo surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 10 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
