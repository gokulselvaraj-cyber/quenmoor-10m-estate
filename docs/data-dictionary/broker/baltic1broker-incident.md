# Baltic1Broker Incident

Every change to a baltic1broker incident is written to the audit table with the user id and a timestamp.
Every change to a baltic1broker incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| container count | int | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Claims team.
