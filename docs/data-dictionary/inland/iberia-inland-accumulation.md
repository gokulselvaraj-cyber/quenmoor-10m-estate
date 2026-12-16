# Iberia Inland Accumulation

Every change to a iberia inland accumulation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia inland accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| insured name | str | 60 |

Owner: Reinsurance team.
