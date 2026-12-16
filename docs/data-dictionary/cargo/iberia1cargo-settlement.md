# Iberia1Cargo Settlement

Every change to a iberia1cargo settlement is written to the audit table with the user id and a timestamp.
Every change to a iberia1cargo settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| line count | int | 5 |
| expiry date | date | 8 |
| peril code | code | 4 |
| currency code | code | 3 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Reinsurance team.
