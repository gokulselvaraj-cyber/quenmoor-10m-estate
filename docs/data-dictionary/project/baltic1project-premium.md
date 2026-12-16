# Baltic1Project Premium

Underwriting authority limits apply to the baltic1project premium; amounts above the limit go to a referral queue.
The baltic1project premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| created by | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
