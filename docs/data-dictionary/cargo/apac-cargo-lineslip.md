# Apac Cargo Lineslip

The nightly batch picks up open apac cargo lineslip records and carries them into the bordereau extract.
Every change to a apac cargo lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Reinsurance team.
