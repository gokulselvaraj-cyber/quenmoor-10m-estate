# Emea Reinsurance Hold

Every change to a emea reinsurance hold is written to the audit table with the user id and a timestamp.
Every change to a emea reinsurance hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
