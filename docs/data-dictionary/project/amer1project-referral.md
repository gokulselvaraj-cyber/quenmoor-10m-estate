# Amer1Project Referral

Finance reconciles the amer1project referral totals against the ledger at the end of each period.
Every change to a amer1project referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Underwriting team.
