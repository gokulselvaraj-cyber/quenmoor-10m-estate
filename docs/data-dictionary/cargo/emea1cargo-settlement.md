# Emea1Cargo Settlement

Every change to a emea1cargo settlement is written to the audit table with the user id and a timestamp.
Every change to a emea1cargo settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 12 |
| currency code | code | 3 |
| broker ref | str | 14 |
| peril code | code | 4 |
| effective date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| expiry date | date | 8 |
| line count | int | 5 |
| country code | code | 2 |

Owner: Claims team.
