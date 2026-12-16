# Emea1Reinsurance Premium

Finance reconciles the emea1reinsurance premium totals against the ledger at the end of each period.
Every change to a emea1reinsurance premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 10 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Claims team.
