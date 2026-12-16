# Apac Fleet Instalment

The nightly batch picks up open apac fleet instalment records and carries them into the bordereau extract.
The nightly batch picks up open apac fleet instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |
| remarks | str | 120 |

Owner: Finance team.
