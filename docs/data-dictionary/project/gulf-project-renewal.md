# Gulf Project Renewal

Every change to a gulf project renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf project renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 16 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Claims team.
