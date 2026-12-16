# Baltic1Project Hold

Underwriting authority limits apply to the baltic1project hold; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1project hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| cargo class | code | 4 |
| effective date | date | 8 |

Owner: Underwriting team.
