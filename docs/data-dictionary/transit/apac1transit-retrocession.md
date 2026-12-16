# Apac1Transit Retrocession

The nightly batch picks up open apac1transit retrocession records and carries them into the bordereau extract.
Every change to a apac1transit retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| transit ref | str | 16 |
| cargo class | code | 4 |
| priority | int | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Reinsurance team.
