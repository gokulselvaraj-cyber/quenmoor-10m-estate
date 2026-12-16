# Levant Inland Referral

The nightly batch picks up open levant inland referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant inland referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| created by | str | 12 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
