# Levant Reinsurance Treaty

The nightly batch picks up open levant reinsurance treaty records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant reinsurance treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
