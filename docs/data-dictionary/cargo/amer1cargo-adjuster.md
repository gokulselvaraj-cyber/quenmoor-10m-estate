# Amer1Cargo Adjuster

The nightly batch picks up open amer1cargo adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1cargo adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
