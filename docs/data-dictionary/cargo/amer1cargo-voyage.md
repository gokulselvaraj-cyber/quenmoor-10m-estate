# Amer1Cargo Voyage

Every change to a amer1cargo voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 16 |
| priority | int | 3 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| net amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
