# Apac Offshore Coverage

The nightly batch picks up open apac offshore coverage records and carries them into the bordereau extract.
Every change to a apac offshore coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| peril code | code | 4 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
