# Apac Project Journal

Underwriting authority limits apply to the apac project journal; amounts above the limit go to a referral queue.
The nightly batch picks up open apac project journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
