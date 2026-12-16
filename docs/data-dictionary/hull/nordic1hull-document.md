# Nordic1Hull Document

Every change to a nordic1hull document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1hull document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| priority | int | 3 |
| country code | code | 2 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
