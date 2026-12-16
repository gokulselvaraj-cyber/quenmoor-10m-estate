# Apac Transit Port

The nightly batch picks up open apac transit port records and carries them into the bordereau extract.
The nightly batch picks up open apac transit port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Underwriting team.
