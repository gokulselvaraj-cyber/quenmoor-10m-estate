# Emea2Fleet Instalment

The nightly batch picks up open emea2fleet instalment records and carries them into the bordereau extract.
Every change to a emea2fleet instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| priority | int | 3 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
