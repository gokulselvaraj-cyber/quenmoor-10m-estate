# Amer1Reinsurance Adjuster

Underwriting authority limits apply to the amer1reinsurance adjuster; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1reinsurance adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| line count | int | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Underwriting team.
