# Amer1Offshore Insured

Every change to a amer1offshore insured is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer1offshore insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Claims team.
