# Emea1Inland Adjuster

Underwriting authority limits apply to the emea1inland adjuster; amounts above the limit go to a referral queue.
Every change to a emea1inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| created by | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| sum insured | dec | 15 |
| country code | code | 2 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
