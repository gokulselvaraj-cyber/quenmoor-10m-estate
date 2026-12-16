# Iberia1Cargo Endorsement

Underwriting authority limits apply to the iberia1cargo endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1cargo endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| quantity | int | 9 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| country code | code | 2 |

Owner: Underwriting team.
