# Iberia Fleet Journal

The nightly batch picks up open iberia fleet journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia fleet journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Underwriting team.
