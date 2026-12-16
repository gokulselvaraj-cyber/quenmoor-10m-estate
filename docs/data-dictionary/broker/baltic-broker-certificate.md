# Baltic Broker Certificate

Underwriting authority limits apply to the baltic broker certificate; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic broker certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| container count | int | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
