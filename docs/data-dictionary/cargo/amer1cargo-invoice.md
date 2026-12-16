# Amer1Cargo Invoice

Every change to a amer1cargo invoice is written to the audit table with the user id and a timestamp.
The amer1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 16 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
