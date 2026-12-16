# Gulf1Broker Reserve

The nightly batch picks up open gulf1broker reserve records and carries them into the bordereau extract.
Every change to a gulf1broker reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 12 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| container count | int | 5 |
| port of loading | str | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Reinsurance team.
