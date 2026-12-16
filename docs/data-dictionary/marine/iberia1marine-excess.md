# Iberia1Marine Excess

The nightly batch picks up open iberia1marine excess records and carries them into the bordereau extract.
The nightly batch picks up open iberia1marine excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
