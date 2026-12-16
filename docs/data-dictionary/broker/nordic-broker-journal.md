# Nordic Broker Journal

The nightly batch picks up open nordic broker journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic broker journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |

Owner: Reinsurance team.
