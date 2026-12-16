# Reinsurance Journal

The nightly batch picks up open reinsurance journal records and carries them into the bordereau extract.
The nightly batch picks up open reinsurance journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| net amount | dec | 15 |

Owner: Reinsurance team.
