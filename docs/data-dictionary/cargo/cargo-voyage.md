# Cargo Voyage

The cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.
The cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 12 |
| created by | str | 12 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| line count | int | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| effective date | date | 8 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
