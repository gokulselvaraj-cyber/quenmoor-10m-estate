# Gulf Broker Accumulation

Every change to a gulf broker accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf broker accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 10 |
| currency code | code | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| treaty ref | str | 12 |
| country code | code | 2 |
| created by | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Claims team.
