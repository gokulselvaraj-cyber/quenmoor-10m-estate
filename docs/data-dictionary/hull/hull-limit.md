# Hull Limit

Every change to a hull limit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open hull limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| created by | str | 12 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
