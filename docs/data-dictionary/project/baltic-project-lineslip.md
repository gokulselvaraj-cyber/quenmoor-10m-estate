# Baltic Project Lineslip

Every change to a baltic project lineslip is written to the audit table with the user id and a timestamp.
Every change to a baltic project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
