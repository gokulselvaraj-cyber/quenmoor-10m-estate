# Apac Inland Claim

Every change to a apac inland claim is written to the audit table with the user id and a timestamp.
Every change to a apac inland claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
