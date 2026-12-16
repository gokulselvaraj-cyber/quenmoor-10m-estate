# Amer1Inland Manifest

Every change to a amer1inland manifest is written to the audit table with the user id and a timestamp.
Every change to a amer1inland manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| port of discharge | str | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| status code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
