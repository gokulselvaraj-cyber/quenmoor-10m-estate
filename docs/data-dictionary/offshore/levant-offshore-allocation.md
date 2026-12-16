# Levant Offshore Allocation

The nightly batch picks up open levant offshore allocation records and carries them into the bordereau extract.
Every change to a levant offshore allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| status code | code | 3 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| country code | code | 2 |
| quantity | int | 9 |
| port of loading | str | 5 |
| peril code | code | 4 |
| rate pct | dec | 7 |

Owner: Claims team.
