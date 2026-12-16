# Iberia Fleet Binder

Every change to a iberia fleet binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia fleet binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| fleet ref | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| status code | code | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
