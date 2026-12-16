# Gulf Reinsurance Policy

The gulf reinsurance policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf reinsurance policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| reinsurance ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Finance team.
