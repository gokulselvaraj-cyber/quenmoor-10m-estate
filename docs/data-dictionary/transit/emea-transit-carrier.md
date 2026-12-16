# Emea Transit Carrier

Every change to a emea transit carrier is written to the audit table with the user id and a timestamp.
Finance reconciles the emea transit carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| container count | int | 5 |
| expiry date | date | 8 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
