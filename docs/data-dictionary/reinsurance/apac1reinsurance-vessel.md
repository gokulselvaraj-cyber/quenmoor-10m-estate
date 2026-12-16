# Apac1Reinsurance Vessel

The nightly batch picks up open apac1reinsurance vessel records and carries them into the bordereau extract.
Every change to a apac1reinsurance vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 16 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| priority | int | 3 |
| created by | str | 12 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| port of loading | str | 5 |

Owner: Claims team.
