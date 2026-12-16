# Emea Transit Exposure

The nightly batch picks up open emea transit exposure records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea transit exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| remarks | str | 120 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Operations team.
