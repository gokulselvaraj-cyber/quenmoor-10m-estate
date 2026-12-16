# Baltic1Reinsurance Premium

Underwriting authority limits apply to the baltic1reinsurance premium; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1reinsurance premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
