# Emea Project Premium

The nightly batch picks up open emea project premium records and carries them into the bordereau extract.
Every change to a emea project premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| country code | code | 2 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| priority | int | 3 |
| net amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
