# Levant2Offshore Deductible

The nightly batch picks up open levant2offshore deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 10 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
