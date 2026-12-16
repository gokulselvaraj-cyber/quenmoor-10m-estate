# Emea2Reinsurance Allocation

Every change to a emea2reinsurance allocation is written to the audit table with the user id and a timestamp.
Every change to a emea2reinsurance allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |

Owner: Underwriting team.
