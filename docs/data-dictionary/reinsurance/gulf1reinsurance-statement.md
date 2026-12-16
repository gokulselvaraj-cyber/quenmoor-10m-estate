# Gulf1Reinsurance Statement

Underwriting authority limits apply to the gulf1reinsurance statement; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1reinsurance statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 12 |
| net amount | dec | 15 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
