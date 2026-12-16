# Apac Project Recovery

Underwriting authority limits apply to the apac project recovery; amounts above the limit go to a referral queue.
Every change to a apac project recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Reinsurance team.
