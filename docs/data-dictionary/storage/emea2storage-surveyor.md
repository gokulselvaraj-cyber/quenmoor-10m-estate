# Emea2Storage Surveyor

The nightly batch picks up open emea2storage surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2storage surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
