# Baltic Fleet Referral

The nightly batch picks up open baltic fleet referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic fleet referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 10 |
| created by | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Claims team.
