# Storage Statement

Every change to a storage statement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open storage statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| created by | str | 12 |

Owner: Claims team.
