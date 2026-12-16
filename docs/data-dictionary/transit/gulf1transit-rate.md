# Gulf1Transit Rate

Every change to a gulf1transit rate is written to the audit table with the user id and a timestamp.
Every change to a gulf1transit rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| container count | int | 5 |
| broker ref | str | 14 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Reinsurance team.
