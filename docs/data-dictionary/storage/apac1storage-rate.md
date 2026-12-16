# Apac1Storage Rate

Every change to a apac1storage rate is written to the audit table with the user id and a timestamp.
The apac1storage rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| created by | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Operations team.
