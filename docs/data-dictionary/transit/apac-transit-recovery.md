# Apac Transit Recovery

Every change to a apac transit recovery is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac transit recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 12 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Underwriting team.
