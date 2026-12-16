# Fleet Allocation

Underwriting authority limits apply to the fleet allocation; amounts above the limit go to a referral queue.
The nightly batch picks up open fleet allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| container count | int | 5 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
