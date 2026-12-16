# Iberia1Broker Claim

Underwriting authority limits apply to the iberia1broker claim; amounts above the limit go to a referral queue.
Every change to a iberia1broker claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| priority | int | 3 |
| country code | code | 2 |
| quantity | int | 9 |
| created ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
