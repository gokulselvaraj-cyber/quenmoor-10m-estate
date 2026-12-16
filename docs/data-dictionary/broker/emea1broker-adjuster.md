# Emea1Broker Adjuster

Every change to a emea1broker adjuster is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1broker adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
