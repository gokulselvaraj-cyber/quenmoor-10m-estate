# Iberia1Cargo Carrier

Every change to a iberia1cargo carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1cargo carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
