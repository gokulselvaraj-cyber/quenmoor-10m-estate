# Gulf Fleet Manifest

Every change to a gulf fleet manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf fleet manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
