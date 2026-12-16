# Baltic1Transit Certificate

Underwriting authority limits apply to the baltic1transit certificate; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1transit certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 10 |
| effective date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |

Owner: Operations team.
