# Levant Cargo Depot

The nightly batch picks up open levant cargo depot records and carries them into the bordereau extract.
Every change to a levant cargo depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Operations team.
