# Amer1Broker Accumulation

The nightly batch picks up open amer1broker accumulation records and carries them into the bordereau extract.
The nightly batch picks up open amer1broker accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| country code | code | 2 |
| container count | int | 5 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| priority | int | 3 |
| quantity | int | 9 |

Owner: Claims team.
