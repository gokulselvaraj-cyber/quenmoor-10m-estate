# Amer Fleet Audit

The nightly batch picks up open amer fleet audit records and carries them into the bordereau extract.
The nightly batch picks up open amer fleet audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |
| status code | code | 3 |
| priority | int | 3 |
| country code | code | 2 |
| created by | str | 12 |
| updated ts | ts | 26 |

Owner: Operations team.
