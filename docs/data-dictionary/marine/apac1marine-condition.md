# Apac1Marine Condition

The nightly batch picks up open apac1marine condition records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1marine condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 10 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| lien flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
