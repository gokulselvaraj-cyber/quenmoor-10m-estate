# Gulf Reinsurance Vessel

The gulf reinsurance vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf reinsurance vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Finance team.
