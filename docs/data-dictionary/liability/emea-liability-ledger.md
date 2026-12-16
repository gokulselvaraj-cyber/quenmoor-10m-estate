# Emea Liability Ledger

Every change to a emea liability ledger is written to the audit table with the user id and a timestamp.
Every change to a emea liability ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| created by | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Operations team.
