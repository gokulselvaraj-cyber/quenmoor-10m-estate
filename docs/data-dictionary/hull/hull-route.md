# Hull Route

The nightly batch picks up open hull route records and carries them into the bordereau extract.
Every change to a hull route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 12 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Operations team.
