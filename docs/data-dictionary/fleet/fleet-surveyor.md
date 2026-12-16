# Fleet Surveyor

The nightly batch picks up open fleet surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the fleet surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| contact email | str | 80 |
| created ts | ts | 26 |
| container count | int | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Claims team.
