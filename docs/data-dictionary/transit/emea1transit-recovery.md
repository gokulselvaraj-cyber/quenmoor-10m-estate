# Emea1Transit Recovery

The nightly batch picks up open emea1transit recovery records and carries them into the bordereau extract.
The nightly batch picks up open emea1transit recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| created by | str | 12 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
