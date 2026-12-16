# Levant2Marine Inspection

Every change to a levant2marine inspection is written to the audit table with the user id and a timestamp.
The levant2marine inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| marine ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |
| currency code | code | 3 |
| priority | int | 3 |

Owner: Operations team.
