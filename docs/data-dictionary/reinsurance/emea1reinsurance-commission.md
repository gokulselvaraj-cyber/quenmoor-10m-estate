# Emea1Reinsurance Commission

The nightly batch picks up open emea1reinsurance commission records and carries them into the bordereau extract.
Every change to a emea1reinsurance commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 16 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| created by | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Underwriting team.
