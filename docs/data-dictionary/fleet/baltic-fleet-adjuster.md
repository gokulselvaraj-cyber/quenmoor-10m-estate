# Baltic Fleet Adjuster

Every change to a baltic fleet adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic fleet adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 10 |
| country code | code | 2 |
| container count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.
