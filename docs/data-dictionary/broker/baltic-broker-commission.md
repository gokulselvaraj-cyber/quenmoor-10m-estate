# Baltic Broker Commission

Underwriting authority limits apply to the baltic broker commission; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic broker commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| insured name | str | 60 |
| vessel name | str | 40 |

Owner: Claims team.
