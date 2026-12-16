# Iberia Broker Clause

The iberia broker clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia broker clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| quantity | int | 9 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Operations team.
