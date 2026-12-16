# Baltic Fleet Insured

The nightly batch picks up open baltic fleet insured records and carries them into the bordereau extract.
Every change to a baltic fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| created by | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| insured name | str | 60 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
