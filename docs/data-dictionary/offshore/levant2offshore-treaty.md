# Levant2Offshore Treaty

The nightly batch picks up open levant2offshore treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Reinsurance team.
