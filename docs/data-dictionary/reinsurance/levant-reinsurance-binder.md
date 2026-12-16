# Levant Reinsurance Binder

The nightly batch picks up open levant reinsurance binder records and carries them into the bordereau extract.
Every change to a levant reinsurance binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 10 |
| port of loading | str | 5 |
| container count | int | 5 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| insured name | str | 60 |
| status code | code | 3 |

Owner: Finance team.
