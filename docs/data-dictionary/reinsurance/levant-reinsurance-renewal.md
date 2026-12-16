# Levant Reinsurance Renewal

The levant reinsurance renewal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant reinsurance renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Claims team.
