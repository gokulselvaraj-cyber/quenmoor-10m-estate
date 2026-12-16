# Gulf1Storage Accumulation

The gulf1storage accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1storage accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| country code | code | 2 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
