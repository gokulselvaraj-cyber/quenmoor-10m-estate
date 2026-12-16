# Baltic1Marine Coverage

The nightly batch picks up open baltic1marine coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1marine coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| broker ref | str | 14 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
