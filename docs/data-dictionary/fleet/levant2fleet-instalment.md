# Levant2Fleet Instalment

The nightly batch picks up open levant2fleet instalment records and carries them into the bordereau extract.
Finance reconciles the levant2fleet instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| quantity | int | 9 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |
| priority | int | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |

Owner: Claims team.
