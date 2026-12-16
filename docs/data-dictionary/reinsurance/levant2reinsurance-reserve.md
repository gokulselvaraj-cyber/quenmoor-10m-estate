# Levant2Reinsurance Reserve

Every change to a levant2reinsurance reserve is written to the audit table with the user id and a timestamp.
Every change to a levant2reinsurance reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| status code | code | 3 |
| port of loading | str | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| country code | code | 2 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Claims team.
