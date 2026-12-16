# Apac Reinsurance Cession

The nightly batch picks up open apac reinsurance cession records and carries them into the bordereau extract.
Every change to a apac reinsurance cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
