# Baltic1Fleet Manifest

Every change to a baltic1fleet manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1fleet manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |

Owner: Claims team.
