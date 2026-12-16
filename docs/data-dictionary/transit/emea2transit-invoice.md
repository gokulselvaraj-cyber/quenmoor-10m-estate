# Emea2Transit Invoice

The nightly batch picks up open emea2transit invoice records and carries them into the bordereau extract.
The nightly batch picks up open emea2transit invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
