# Apac1Marine Exclusion

The nightly batch picks up open apac1marine exclusion records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1marine exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Underwriting team.
