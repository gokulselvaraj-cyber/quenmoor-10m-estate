# Emea Reinsurance Voyage

The nightly batch picks up open emea reinsurance voyage records and carries them into the bordereau extract.
The nightly batch picks up open emea reinsurance voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| container count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |

Owner: Reinsurance team.
