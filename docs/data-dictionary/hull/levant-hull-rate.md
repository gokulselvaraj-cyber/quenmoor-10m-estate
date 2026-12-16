# Levant Hull Rate

Every change to a levant hull rate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant hull rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| priority | int | 3 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
