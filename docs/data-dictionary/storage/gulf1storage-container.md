# Gulf1Storage Container

Every change to a gulf1storage container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1storage container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| priority | int | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
