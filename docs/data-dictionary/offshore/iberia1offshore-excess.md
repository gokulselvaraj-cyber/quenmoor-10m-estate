# Iberia1Offshore Excess

Every change to a iberia1offshore excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1offshore excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 12 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| country code | code | 2 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
