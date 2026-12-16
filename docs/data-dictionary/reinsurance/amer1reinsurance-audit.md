# Amer1Reinsurance Audit

The nightly batch picks up open amer1reinsurance audit records and carries them into the bordereau extract.
The nightly batch picks up open amer1reinsurance audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Operations team.
