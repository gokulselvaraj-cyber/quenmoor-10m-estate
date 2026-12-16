# Apac1Reinsurance Instalment

Every change to a apac1reinsurance instalment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1reinsurance instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 10 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| created by | str | 12 |

Owner: Underwriting team.
