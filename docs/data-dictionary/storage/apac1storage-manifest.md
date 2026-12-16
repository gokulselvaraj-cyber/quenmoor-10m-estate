# Apac1Storage Manifest

Every change to a apac1storage manifest is written to the audit table with the user id and a timestamp.
Every change to a apac1storage manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| broker ref | str | 14 |

Owner: Reinsurance team.
