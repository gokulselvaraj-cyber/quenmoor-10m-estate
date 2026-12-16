# Levant2Reinsurance Slip

Every change to a levant2reinsurance slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2reinsurance slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 12 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| currency code | code | 3 |

Owner: Finance team.
