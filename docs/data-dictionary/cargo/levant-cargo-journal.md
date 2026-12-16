# Levant Cargo Journal

The levant cargo journal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant cargo journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| contact email | str | 80 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| priority | int | 3 |

Owner: Finance team.
