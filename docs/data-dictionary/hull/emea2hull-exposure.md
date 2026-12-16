# Emea2Hull Exposure

Every change to a emea2hull exposure is written to the audit table with the user id and a timestamp.
Every change to a emea2hull exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| port of loading | str | 5 |
| effective date | date | 8 |
| treaty ref | str | 12 |

Owner: Operations team.
