# Emea1Reinsurance Rate

The nightly batch picks up open emea1reinsurance rate records and carries them into the bordereau extract.
Every change to a emea1reinsurance rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 16 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| line count | int | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
