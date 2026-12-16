# Amer Liability Rate

Every change to a amer liability rate is written to the audit table with the user id and a timestamp.
The amer liability rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Underwriting team.
