# Emea1Reinsurance Policy

The nightly batch picks up open emea1reinsurance policy records and carries them into the bordereau extract.
Every change to a emea1reinsurance policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| line count | int | 5 |
| created by | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |
| status code | code | 3 |
| broker ref | str | 14 |
| priority | int | 3 |

Owner: Underwriting team.
