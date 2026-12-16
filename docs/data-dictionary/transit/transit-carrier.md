# Transit Carrier

The nightly batch picks up open transit carrier records and carries them into the bordereau extract.
The nightly batch picks up open transit carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |
| priority | int | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |
| country code | code | 2 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Underwriting team.
