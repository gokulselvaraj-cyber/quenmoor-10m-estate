# Emea1Project Peril

Finance reconciles the emea1project peril totals against the ledger at the end of each period.
Every change to a emea1project peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Finance team.
