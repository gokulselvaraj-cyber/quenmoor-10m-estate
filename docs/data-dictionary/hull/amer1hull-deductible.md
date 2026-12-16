# Amer1Hull Deductible

Underwriting authority limits apply to the amer1hull deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1hull deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |
| effective date | date | 8 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Underwriting team.
