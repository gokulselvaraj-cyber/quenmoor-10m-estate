# Apac Offshore Certificate

Every change to a apac offshore certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac offshore certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| created by | str | 12 |
| port of loading | str | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |

Owner: Claims team.
