# Amer Marine Commission

The nightly batch picks up open amer marine commission records and carries them into the bordereau extract.
Every change to a amer marine commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
