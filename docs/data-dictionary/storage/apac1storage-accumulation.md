# Apac1Storage Accumulation

Every change to a apac1storage accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1storage accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| storage ref | str | 16 |
| container count | int | 5 |
| peril code | code | 4 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Operations team.
