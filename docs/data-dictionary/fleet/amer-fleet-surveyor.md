# Amer Fleet Surveyor

Every change to a amer fleet surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer fleet surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 10 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| remarks | str | 120 |
| line count | int | 5 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| status code | code | 3 |
| gross amount | dec | 15 |

Owner: Operations team.
