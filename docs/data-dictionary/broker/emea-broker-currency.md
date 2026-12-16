# Emea Broker Currency

The nightly batch picks up open emea broker currency records and carries them into the bordereau extract.
Every change to a emea broker currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |

Owner: Operations team.
