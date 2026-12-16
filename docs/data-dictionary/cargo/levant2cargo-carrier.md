# Levant2Cargo Carrier

The nightly batch picks up open levant2cargo carrier records and carries them into the bordereau extract.
Every change to a levant2cargo carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| effective date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Claims team.
