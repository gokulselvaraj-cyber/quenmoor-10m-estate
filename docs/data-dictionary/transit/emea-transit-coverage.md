# Emea Transit Coverage

Every change to a emea transit coverage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea transit coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Reinsurance team.
