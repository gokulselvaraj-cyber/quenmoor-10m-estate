# Levant Offshore Cancellation

The nightly batch picks up open levant offshore cancellation records and carries them into the bordereau extract.
Every change to a levant offshore cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Finance team.
