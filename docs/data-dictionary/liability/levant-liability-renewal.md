# Levant Liability Renewal

Every change to a levant liability renewal is written to the audit table with the user id and a timestamp.
The levant liability renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| status code | code | 3 |
| line count | int | 5 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
