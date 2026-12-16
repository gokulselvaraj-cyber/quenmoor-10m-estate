# Iberia1Offshore Deductible

The nightly batch picks up open iberia1offshore deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 12 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |

Owner: Reinsurance team.
