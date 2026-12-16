# Amer Liability Deductible

The nightly batch picks up open amer liability deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer liability deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |

Owner: Underwriting team.
