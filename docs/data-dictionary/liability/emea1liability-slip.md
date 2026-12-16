# Emea1Liability Slip

Every change to a emea1liability slip is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1liability slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| priority | int | 3 |
| container count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
