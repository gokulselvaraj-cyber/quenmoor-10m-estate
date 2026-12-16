# Iberia1Broker Binder

The iberia1broker binder is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1broker binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| country code | code | 2 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
