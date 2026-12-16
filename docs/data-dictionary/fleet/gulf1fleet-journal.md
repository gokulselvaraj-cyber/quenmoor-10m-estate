# Gulf1Fleet Journal

The nightly batch picks up open gulf1fleet journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1fleet journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| fleet ref | str | 16 |
| priority | int | 3 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
