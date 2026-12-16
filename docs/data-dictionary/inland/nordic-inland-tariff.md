# Nordic Inland Tariff

Underwriting authority limits apply to the nordic inland tariff; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic inland tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.
