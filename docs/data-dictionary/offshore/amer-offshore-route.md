# Amer Offshore Route

Every change to a amer offshore route is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer offshore route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| priority | int | 3 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Underwriting team.
