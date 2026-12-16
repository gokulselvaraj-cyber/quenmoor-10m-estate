# Levant Offshore Accumulation

The nightly batch picks up open levant offshore accumulation records and carries them into the bordereau extract.
Every change to a levant offshore accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| expiry date | date | 8 |
| remarks | str | 120 |
| container count | int | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
