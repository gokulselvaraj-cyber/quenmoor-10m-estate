# Gulf1Broker Statement

Underwriting authority limits apply to the gulf1broker statement; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| priority | int | 3 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| container count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
