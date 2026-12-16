# Gulf1Project Payment

Every change to a gulf1project payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1project payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| currency code | code | 3 |

Owner: Claims team.
