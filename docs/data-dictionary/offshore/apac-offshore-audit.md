# Apac Offshore Audit

Every change to a apac offshore audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac offshore audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
