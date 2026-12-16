# Amer1Inland Journal

Underwriting authority limits apply to the amer1inland journal; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1inland journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Claims team.
