# Amer1Broker Exclusion

Every change to a amer1broker exclusion is written to the audit table with the user id and a timestamp.
The amer1broker exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| effective date | date | 8 |
| priority | int | 3 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Underwriting team.
